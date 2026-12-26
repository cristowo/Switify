// c++ -std=c++20 -Iapp/src -I<nlohmann include> phase2/tests/phone_play_tests.cpp
#undef NDEBUG
#include <cassert>
#include <cstdio>

#include "phone_play.hpp"

using Bytes = std::vector<uint8_t>;
using Json = nlohmann::json;

static void varint(Bytes& out, uint64_t value) {
  for (; value >= 0x80; value >>= 7) out.push_back(uint8_t(value) | 0x80);
  out.push_back(uint8_t(value));
}
static Bytes number(uint32_t field, uint64_t value) {
  Bytes out;
  varint(out, field << 3);
  varint(out, value);
  return out;
}
static Bytes bytes(uint32_t field, const Bytes& value) {
  Bytes out;
  varint(out, field << 3 | 2);
  varint(out, value.size());
  out.insert(out.end(), value.begin(), value.end());
  return out;
}
static Bytes text(uint32_t field, const std::string& value) {
  return bytes(field, Bytes(value.begin(), value.end()));
}
static Bytes operator+(Bytes left, const Bytes& right) {
  left.insert(left.end(), right.begin(), right.end());
  return left;
}

int main() {
  // Volume: a 0 is left out of the message.
  assert(phoneVolume({}) == 0);
  assert(phoneVolume(bytes(2, number(1, 1))) == 0);
  assert(phoneVolume(number(1, 7167)) == 7167);
  assert(phoneVolume(number(1, 90000)) == 65535);

  {  // a song of a playlist
    PhonePlay play;
    assert(readPhonePlay(Json::parse(R"({"context":{"uri":"spotify:playlist:p",
      "metadata":{"context_description":"Mine"}},"options":{"initially_paused":true,
      "skip_to":{"track_uri":"spotify:track:b","track_index":61}}})"), play));
    assert(play.context == "spotify:playlist:p" && play.contextName == "Mine");
    assert(play.track == "spotify:track:b" && play.index == 61 && play.paused);
  }
  {  // a search: its songs come along, and the one tapped only by its uid
    PhonePlay play;
    assert(readPhonePlay(Json::parse(R"({"context":{"uri":"spotify:search:x","pages":[
      {"tracks":[{"uri":"spotify:track:a","uid":"1"},{"uid":"9"},{"uri":"spotify:track:b","uid":"2"}]},
      null,{"tracks":null}]},"options":{"skip_to":{"track_uid":"2"}}})"), play));
    assert(play.track == "spotify:track:b" && play.tracks.size() == 2 && !play.paused);
  }
  {  // a song on its own
    PhonePlay play;
    assert(readPhonePlay(Json::parse(R"({"context":{"uri":"spotify:track:a"}})"), play));
    assert(play.track == "spotify:track:a" && play.index == -1);
  }
  {  // nothing, or not what it should be
    PhonePlay play;
    assert(!readPhonePlay(Json::object(), play));
    assert(!readPhonePlay(Json::parse(R"({"context":null,"options":[1],"x":2})"), play));
  }

  const Bytes state =
      bytes(1, number(1, 1)) +
      bytes(2, number(1, 1000) + number(2, 5000) + bytes(5, text(1, "spotify:track:a"))) +
      bytes(3, bytes(2, text(1, "spotify:album:z")));
  {  // it played on for 2 s since it was measured
    PhonePlay play;
    assert(readPhoneTransfer(state, "", 3000, play));
    assert(play.track == "spotify:track:a" && play.context == "spotify:album:z");
    assert(play.positionMs == 7000 && !play.paused);
  }
  {  // paused: where it was, and the song only by its number
    PhonePlay play;
    assert(readPhoneTransfer(
        bytes(2, number(1, 1000) + number(2, 5000) + number(4, 1) +
                     bytes(5, bytes(3, Bytes(16, 0)))), "restore", 9000, play));
    assert(play.positionMs == 5000 && play.paused && play.context.empty());
    assert(play.track == "spotify:track:0000000000000000000000");
  }
  {
    PhonePlay play;
    assert(!readPhoneTransfer({}, "", 1, play));
    assert(!readPhoneTransfer({0xff, 0xff}, "", 1, play));
  }
  std::puts("phone play ok");
}
