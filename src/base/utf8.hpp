#pragma once
#include <cstdint>
#include <expected>
#include <string_view>

namespace cf {
// Consume one Unicode scalar. The position after an error identifies the
// inspected prefix. A caller doing recovery can restart at the next byte.
inline std::expected<uint32_t, const char *> read_utf8(std::string_view s,
                                                       size_t &p) {
  if (p >= s.size())
    return std::unexpected("missing UTF-8 sequence");
  auto c = uint8_t(s[p++]);
  if (c < 128)
    return c;
  int count = c >= 0xc2 && c <= 0xdf   ? 1
              : c >= 0xe0 && c <= 0xef ? 2
              : c >= 0xf0 && c <= 0xf4 ? 3
                                       : 0;
  if (!count || s.size() - p < size_t(count))
    return std::unexpected("invalid UTF-8 sequence");
  uint32_t cp = c & (0x3f >> count);
  for (int i = 0; i < count; ++i) {
    auto b = uint8_t(s[p++]);
    if ((b & 192) != 128)
      return std::unexpected("invalid UTF-8 continuation");
    cp = cp * 64 + (b & 63);
  }
  if ((count == 2 && cp < 2048) || (count == 3 && cp < 65536) ||
      cp > 0x10ffff || (cp >= 0xd800 && cp <= 0xdfff))
    return std::unexpected("invalid unicode scalar");
  return cp;
}
inline bool valid_utf8(std::string_view s) {
  for (size_t i = 0; i < s.size();)
    if (!read_utf8(s, i))
      return false;
  return true;
}
} // namespace cf
