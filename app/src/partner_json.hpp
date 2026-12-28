#pragma once

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

#include <nlohmann/json.hpp>

// A Pathfinder answer without the parts nothing here reads. A search is 260 KB
// of JSON and took some megabytes once parsed: more than the background
// service has, so it failed with std::bad_alloc.
inline nlohmann::json parsePartnerJson(const std::vector<uint8_t>& body,
                                       bool search) {
  using Json = nlohmann::json;
  static constexpr std::array<std::string_view, 11> kUnused = {
      "visualIdentity",   "extractedColors", "extractedColorSet",
      "relinkingInformation", "associationsV3", "sharingInfo",
      "members",          "followers",       "currentUserCapabilities",
      "playability",      "attributes"};
  // data.searchV2: the groups search() reads.
  static constexpr auto kGroups = std::to_array<std::string_view>({
      "tracksV2", "playlists",
#ifndef SWITIFY_BACKGROUND_SERVICE
      "episodes", "albumsV2", "albums", "artists", "podcasts",
#endif
  });
  const auto has = [](const auto& names, std::string_view name) {
    for (const auto known : names)
      if (known == name) return true;
    return false;
  };
  bool inSearch = false;
  return Json::parse(
      body.begin(), body.end(),
      [&](int depth, Json::parse_event_t event, Json& value) {
        if (event != Json::parse_event_t::key) return true;
        const std::string_view key = value.get_ref<const std::string&>();
        if (depth == 2) inSearch = search && key == "searchV2";
        if (depth == 3 && inSearch) return has(kGroups, key);
        return !has(kUnused, key);
      });
}
