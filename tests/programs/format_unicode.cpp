#include <cstdio>
#include <format>
#include <string>

namespace {
std::string encoded(unsigned cp) {
  if (cp < 128)
    return std::string(1, char(cp));
  char bytes[4];
  int n = cp < 2048 ? 2 : cp < 65536 ? 3 : 4;
  for (int i = n - 1; i; --i) {
    bytes[i] = char(128 | (cp & 63));
    cp >>= 6;
  }
  bytes[0] = char((n == 2 ? 192 : n == 3 ? 224 : 240) | cp);
  return std::string(bytes, n);
}

int scalars() {
  int count = 0;
  for (unsigned cp = 0; cp < 0x110000; ++cp) {
    int mask = std::getchar();
    if (mask < 0)
      return 1;
    if (cp >= 0xd800 && cp < 0xe000)
      continue;
    auto s = encoded(cp);
    auto prefix = std::format("{:.1}", s);
    auto debug = std::format("{:?}", s);
    bool escaped = debug.size() > 2 && debug[1] == '\\';
    if (prefix != ((mask & 1) ? std::string() : s) ||
        escaped != bool(mask & 2)) {
      std::printf("mismatch U+%x mask %d prefix %zu debug %s\n", cp, mask,
                  prefix.size(), debug.c_str());
      return 2;
    }
    ++count;
  }
  std::printf("%d scalar values\n", count);
  return 0;
}
int sequences() {
  int count = 0, length, width, keep;
  while (std::scanf("%d%d%d", &length, &width, &keep) == 3) {
    std::string s, prefix;
    for (int i = 0; i < length; ++i) {
      unsigned cp;
      if (std::scanf("%u", &cp) != 1)
        return 3;
      s += encoded(cp);
      if (i < keep)
        prefix = s;
    }
    if (std::format("{:.{}}", s, width) != prefix) {
      std::printf("case %d width %d expected %d code points\n", count, width,
                  keep);
      return 4;
    }
    ++count;
  }
  std::printf("%d prefixes\n", count);
  return 0;
}
} // namespace
int main() {
  int result = scalars();
  return result ? result : sequences();
}
