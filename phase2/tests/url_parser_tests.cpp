// g++ -std=c++20 -I../../vendor/cspot/bell/main/io/include url_parser_tests.cpp
#include "URLParser.h"

#include <cassert>
#include <string>

int main() {
  using bell::URLParser;
  // The request that crashed: 120 characters, now with no recursion at all.
  auto u = URLParser::parse(
      "https://api.spotify.com/v1/storage-resolve/files/audio/interactive/"
      "0123456789abcdef0123456789abcdef01234567?alt=json&product=9");
  assert(u.schema == "https" && u.host == "api.spotify.com" && u.port == 443);
  assert(u.path ==
         "/v1/storage-resolve/files/audio/interactive/"
         "0123456789abcdef0123456789abcdef01234567?alt=json&product=9");

  // Far longer than any stack-bound parser would survive.
  const std::string token(20000, 'a');
  u = URLParser::parse("https://audio-ak.spotifycdn.com/audio/x?__token__=" + token);
  assert(u.host == "audio-ak.spotifycdn.com" && u.path == "/audio/x?__token__=" + token);

  u = URLParser::parse("http://127.0.0.1:8080/p/q?x=1#frag");
  assert(u.schema == "http" && u.host == "127.0.0.1" && u.port == 8080 && u.path == "/p/q?x=1");

  u = URLParser::parse("https://host.example");
  assert(u.host == "host.example" && u.path.empty() && u.port == 443);

  u = URLParser::parse("https://host.example?q=1");
  assert(u.host == "host.example" && u.path == "?q=1");

  u = URLParser::parse("http://h/a://b"); // "://" later in the path is not the schema's
  assert(u.schema == "http" && u.host == "h" && u.path == "/a://b" && u.port == 80);
  return 0;
}
