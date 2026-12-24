#include <clocale>
#include <cstdio>
#include <cstring>
#include <cuchar>
#include <cwchar>

// Encode each scalar independently of the library's prefix decoder.
int reference(char *s, unsigned u) {
  if (u < 128) {
    s[0] = static_cast<char>(u);
    return 1;
  }
  int n = u < 2048 ? 2 : u < 65536 ? 3 : 4;
  for (int i = n - 1; i; --i) {
    s[i] = static_cast<char>(128 + u % 64);
    u /= 64;
  }
  s[0] = static_cast<char>((n == 2 ? 192 : n == 3 ? 224 : 240) + u);
  return n;
}

int check(unsigned u) {
  char bytes[4]{}, output[4]{};
  auto n = static_cast<std::size_t>(reference(bytes, u));
  std::mbstate_t in{}, out{};
  if (std::c32rtomb(output, static_cast<char32_t>(u), &out) != n ||
      std::memcmp(bytes, output, n))
    return 1;
  for (std::size_t split = 0; split < n; ++split) {
    char32_t c = 0;
    if (std::mbrtoc32(&c, bytes, split, &in) != std::size_t(-2) ||
        bool(std::mbsinit(&in)) != (split == 0))
      return 2;
    auto count = std::mbrtoc32(&c, bytes + split, n - split, &in);
    if (count != (u ? n - split : 0) || c != u || !std::mbsinit(&in))
      return 3;
  }

  char16_t unit = 0;
  if (std::mbrtoc16(&unit, bytes, n, &in) != (u ? n : 0))
    return 4;
  if (u > 65535) {
    if (unit != 0xd800 + (u - 65536) / 1024 ||
        std::c16rtomb(output, unit, &out) || std::mbsinit(&in) ||
        std::mbsinit(&out))
      return 5;
    if (std::mbrtoc16(&unit, bytes, 0, &in) != std::size_t(-3) ||
        unit != 0xdc00 + u % 1024)
      return 6;
  } else if (unit != u)
    return 7;
  if (std::c16rtomb(output, unit, &out) != n || std::memcmp(bytes, output, n) ||
      !std::mbsinit(&in) || !std::mbsinit(&out))
    return 8;

  for (std::size_t i = 0; i < n; ++i) {
    char8_t b = 0;
    auto count = std::mbrtoc8(&b, bytes, n, &in);
    if (count != (i   ? std::size_t(-3)
                  : u ? n
                      : 0) ||
        b != static_cast<unsigned char>(bytes[i]))
      return 9;
    bool final = i + 1 == n;
    if (std::c8rtomb(output, b, &out) != (final ? n : 0) ||
        bool(std::mbsinit(&in)) != final || bool(std::mbsinit(&out)) != final)
      return 10;
  }
  if (std::memcmp(bytes, output, n))
    return 11;
  if (sizeof(wchar_t) == 4 || u < 65536) {
    wchar_t wide = 0;
    if (std::mbrtowc(&wide, bytes, n, &in) != (u ? n : 0) ||
        static_cast<unsigned>(wide) != u ||
        std::wcrtomb(output, wide, &out) != n || std::memcmp(bytes, output, n))
      return 12;
  }
  return 0;
}
int main() {
  if (!std::setlocale(LC_CTYPE, "C.UTF-8"))
    return 13;
  unsigned tested = 0;
  for (unsigned u = 0; u < 0x110000; ++u) {
    if (u >= 0xd800 && u <= 0xdfff)
      continue;
    if (int error = check(u)) {
      std::printf("U+%04X failed check %d\n", u, error);
      return error;
    }
    ++tested;
  }
  std::printf("%u Unicode scalars\n", tested);
}
