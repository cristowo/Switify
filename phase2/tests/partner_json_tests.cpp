// g++ -std=c++20 -DSWITIFY_BACKGROUND_SERVICE -Iapp/src
//   -Ivendor/cspot/bell/external/nlohmann_json/include phase2/tests/partner_json_tests.cpp
#undef NDEBUG
#include "partner_json.hpp"

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <malloc.h>
#include <new>
#include <string>

static size_t inUse = 0, peak = 0;
void* operator new(size_t size) {
  void* p = std::malloc(size);
  if (!p) throw std::bad_alloc();
  inUse += malloc_usable_size(p);
  if (inUse > peak) peak = inUse;
  return p;
}
void operator delete(void* p) noexcept {
  if (p) inUse -= malloc_usable_size(p);
  std::free(p);
}
void operator delete(void* p, size_t) noexcept { operator delete(p); }

int main() {
  using Json = nlohmann::json;
  const Json colors = {{"colorDark", {{"hex", "#102030"}, {"isFallback", false}}}};
  Json track = {
      {"name", "Song"},
      {"uri", "spotify:track:1"},
      {"artists", {{"items", Json::array({{{"profile", {{"name", "Someone"}}}}})}}},
      {"albumOfTrack", {{"coverArt", {{"sources", Json::array({{{"url", "https://i/1"}, {"width", 300}}})},
                                      {"extractedColors", colors}}}}},
      {"playability", {{"playable", true}}},
      {"visualIdentity", {{"squareCoverImage", colors}}}};
  Json group = {{"items", Json::array()}, {"totalCount", 100}};
  for (int i = 0; i < 60; ++i) group["items"].push_back({{"item", {{"data", track}}}});
  Json search;
  for (const char* key : {"tracksV2", "playlists", "artists", "albumsV2", "episodes",
                          "topResultsV2", "users", "genres", "audiobooks", "podcasts"})
    search[key] = group;
  const std::string text = Json{{"data", {{"searchV2", search}}}, {"extensions", Json::object()}}.dump();
  const std::vector<uint8_t> body(text.begin(), text.end());

  peak = inUse;
  const size_t before = inUse;
  { const Json whole = Json::parse(body); assert(whole["data"]["searchV2"].size() == 10); }
  const size_t wholePeak = peak - before;
  peak = inUse;
  const Json small = parsePartnerJson(body, true);
  const size_t smallPeak = peak - before;
  std::printf("%zu KB of text: %zu KB whole, %zu KB trimmed\n", body.size() / 1024,
              wholePeak / 1024, smallPeak / 1024);
  assert(smallPeak * 4 < wholePeak);

  const Json& kept = small["data"]["searchV2"];
  assert(kept.size() == 2 && kept.contains("tracksV2") && kept.contains("playlists"));
  const Json& song = kept["tracksV2"]["items"][59]["item"]["data"];
  assert(song["artists"]["items"][0]["profile"]["name"] == "Someone"); // not the group
  assert(song["albumOfTrack"]["coverArt"]["sources"][0]["url"] == "https://i/1");
  assert(!song["albumOfTrack"]["coverArt"].contains("extractedColors"));
  assert(!song.contains("playability") && !song.contains("visualIdentity"));

  // Any other page keeps its groups; an error keeps its message.
  const std::string other = R"({"data":{"me":{"artists":[1],"users":[2]}},"errors":[{"message":"no"}]})";
  const Json page = parsePartnerJson({other.begin(), other.end()}, false);
  assert(page == Json::parse(other));
  std::puts("PASS partner_json");
}
