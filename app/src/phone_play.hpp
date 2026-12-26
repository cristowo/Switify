#pragma once
// What a phone asks to hear through Spotify Connect ("play" and "transfer"),
// and the protobuf reading it takes. No engine in here: phase2/tests checks it.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "nlohmann/json.hpp"

inline bool readProtoVarint(const std::vector<uint8_t>& data, size_t& pos,
                     uint64_t& value) {
  value = 0;
  for (int shift = 0; shift < 64 && pos < data.size(); shift += 7) {
    const uint8_t byte = data[pos++];
    value |= static_cast<uint64_t>(byte & 0x7f) << shift;
    if ((byte & 0x80) == 0) return true;
  }
  return false;
}

inline bool findProtoVarint(const std::vector<uint8_t>& data, uint32_t wanted,
                     uint64_t& value) {
  size_t pos = 0;
  while (pos < data.size()) {
    uint64_t key = 0;
    if (!readProtoVarint(data, pos, key)) return false;
    const uint32_t field = static_cast<uint32_t>(key >> 3);
    const uint32_t wire = static_cast<uint32_t>(key & 7);
    if (wire == 0) {
      uint64_t current = 0;
      if (!readProtoVarint(data, pos, current)) return false;
      if (field == wanted) {
        value = current;
        return true;
      }
    } else if (wire == 1) {
      if (pos + 8 > data.size()) return false;
      pos += 8;
    } else if (wire == 2) {
      uint64_t length = 0;
      if (!readProtoVarint(data, pos, length) ||
          length > data.size() - pos)
        return false;
      pos += static_cast<size_t>(length);
    } else if (wire == 5) {
      if (pos + 4 > data.size()) return false;
      pos += 4;
    } else {
      return false;
    }
  }
  return false;
}

inline bool findProtoBytes(const std::vector<uint8_t>& data, uint32_t wanted,
                    std::vector<uint8_t>& value) {
  size_t pos = 0;
  while (pos < data.size()) {
    uint64_t key = 0;
    if (!readProtoVarint(data, pos, key)) return false;
    const uint32_t field = static_cast<uint32_t>(key >> 3);
    const uint32_t wire = static_cast<uint32_t>(key & 7);
    if (wire == 0) {
      uint64_t ignored = 0;
      if (!readProtoVarint(data, pos, ignored)) return false;
    } else if (wire == 1) {
      if (pos + 8 > data.size()) return false;
      pos += 8;
    } else if (wire == 2) {
      uint64_t length = 0;
      if (!readProtoVarint(data, pos, length) ||
          length > data.size() - pos)
        return false;
      if (field == wanted) {
        value.assign(data.begin() + static_cast<std::ptrdiff_t>(pos),
                     data.begin() + static_cast<std::ptrdiff_t>(pos + length));
        return true;
      }
      pos += static_cast<size_t>(length);
    } else if (wire == 5) {
      if (pos + 4 > data.size()) return false;
      pos += 4;
    } else {
      return false;
    }
  }
  return false;
}

inline std::string gidHexToBase62(const std::string& hex) {
  if (hex.size() != 32) return "";
  std::vector<uint8_t> number;
  for (size_t i = 0; i < hex.size(); i += 2) {
    const auto nibble = [](char c) -> int {
      if (c >= '0' && c <= '9') return c - '0';
      if (c >= 'a' && c <= 'f') return c - 'a' + 10;
      if (c >= 'A' && c <= 'F') return c - 'A' + 10;
      return -1;
    };
    const int high = nibble(hex[i]);
    const int low = nibble(hex[i + 1]);
    if (high < 0 || low < 0) return "";
    number.push_back(static_cast<uint8_t>(high * 16 + low));
  }
  static const char* alphabet =
      "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  std::string out;
  for (int digit = 0; digit < 22; ++digit) {
    unsigned remainder = 0;
    for (auto& byte : number) {
      const unsigned value = remainder * 256 + byte;
      byte = static_cast<uint8_t>(value / 62);
      remainder = value % 62;
    }
    out += alphabet[remainder];
  }
  std::reverse(out.begin(), out.end());
  return out;
}

struct PhonePlay {
  std::string context;              // "spotify:playlist:...", or empty
  std::string contextName;
  std::string track;                // the song to start with, or empty
  std::vector<std::string> tracks;  // the context's own, when they came along
  int index = -1;                   // where the song is in the context
  int64_t positionMs = 0;
  bool paused = false;
};

inline const nlohmann::json& phoneObject(const nlohmann::json& from,
                                         const char* key) {
  static const nlohmann::json none = nlohmann::json::object();
  const auto found = from.find(key);
  return found != from.end() && found->is_object() ? *found : none;
}

inline std::string phoneText(const nlohmann::json& from, const char* key) {
  const auto found = from.find(key);
  return found != from.end() && found->is_string() ? found->get<std::string>()
                                                   : std::string();
}

inline bool phoneFlag(const nlohmann::json& from, const char* key,
                      bool otherwise) {
  const auto found = from.find(key);
  return found != from.end() && found->is_boolean() ? found->get<bool>()
                                                    : otherwise;
}

// False when it names nothing to play.
inline bool readPhonePlay(const nlohmann::json& command, PhonePlay& play) {
  const auto& context = phoneObject(command, "context");
  const auto& options = phoneObject(command, "options");
  const auto& start = phoneObject(options, "skip_to");
  play.context = phoneText(context, "uri");
  play.contextName =
      phoneText(phoneObject(context, "metadata"), "context_description");
  play.track = phoneText(start, "track_uri");
  play.paused = phoneFlag(options, "initially_paused", false);
  if (const auto at = start.find("track_index");
      at != start.end() && at->is_number_integer())
    play.index = at->get<int>();
  if (const auto from = options.find("seek_to");
      from != options.end() && from->is_number())
    play.positionMs = from->get<int64_t>();

  const std::string uid = phoneText(start, "track_uid");
  const auto pages = context.find("pages");
  if (pages != context.end() && pages->is_array()) {
    for (const auto& page : *pages) {
      if (!page.is_object()) continue;
      const auto tracks = page.find("tracks");
      if (tracks == page.end() || !tracks->is_array()) continue;
      for (const auto& track : *tracks) {
        if (!track.is_object()) continue;
        const std::string uri = phoneText(track, "uri");
        if (uri.empty()) continue;
        if (play.track.empty() && !uid.empty() &&
            phoneText(track, "uid") == uid)
          play.track = uri;
        play.tracks.push_back(uri);
      }
    }
  }
  // A song tapped on its own is its own context.
  for (const char* alone : {"spotify:track:", "spotify:episode:"})
    if (play.track.empty() && play.context.rfind(alone, 0) == 0)
      play.track = play.context;
  return !play.track.empty() || !play.context.empty() || !play.tracks.empty();
}

// A TransferState: what another device was playing, to go on with here.
inline bool readPhoneTransfer(const std::vector<uint8_t>& state,
                              const std::string& restorePaused, uint64_t nowMs,
                              PhonePlay& play) {
  const auto text = [](const std::vector<uint8_t>& from, uint32_t field) {
    std::vector<uint8_t> bytes;
    findProtoBytes(from, field, bytes);
    return std::string(bytes.begin(), bytes.end());
  };
  std::vector<uint8_t> playback, track, session, context, gid;
  if (findProtoBytes(state, 2, playback)) {
    uint64_t timestamp = 0, position = 0, paused = 0;
    findProtoVarint(playback, 1, timestamp);
    findProtoVarint(playback, 2, position);
    findProtoVarint(playback, 4, paused);
    play.paused = paused != 0;
    play.positionMs = std::max<int64_t>(0, static_cast<int32_t>(position));
    if (!play.paused && timestamp > 0 && nowMs > timestamp)
      play.positionMs += static_cast<int64_t>(nowMs - timestamp);
    if (findProtoBytes(playback, 5, track)) {
      play.track = text(track, 1);
      if (play.track.empty() && findProtoBytes(track, 3, gid)) {
        std::string hex;
        char pair[3];
        for (const uint8_t byte : gid) {
          std::snprintf(pair, sizeof(pair), "%02x", byte);
          hex += pair;
        }
        const std::string id = gidHexToBase62(hex);
        if (!id.empty()) play.track = "spotify:track:" + id;
      }
    }
  }
  if (restorePaused == "pause") play.paused = true;
  if (restorePaused == "resume") play.paused = false;
  if (findProtoBytes(state, 3, session) && findProtoBytes(session, 2, context))
    play.context = text(context, 1);
  return !play.track.empty() || !play.context.empty();
}

// Protobuf leaves a 0 out of the message: no volume in it means silence.
inline uint64_t phoneVolume(const std::vector<uint8_t>& command) {
  uint64_t volume = 0;
  findProtoVarint(command, 1, volume);
  return std::min<uint64_t>(volume, 65535);
}
