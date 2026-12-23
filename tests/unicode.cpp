// Direct checks of the compiler's Unicode engine, independent of host locale.
#include "front/unicode.hpp"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace cf::front::unicode;

int main() {
  std::string mode;
  size_t scalars = 0, names = 0, sequences = 0, failures = 0;
  auto check = [&](bool ok, const std::string &message) {
    if (!ok && failures++ < 10)
      std::cerr << mode << " mismatch for " << message << '\n';
  };
  while (std::cin >> mode) {
    if (mode == "properties") {
      std::string flags;
      if (!(std::cin >> flags) || flags.size() != 0x110000)
        return 2;
      for (uint32_t cp = 0; cp < flags.size(); ++cp) {
        if (cp >= 0xd800 && cp <= 0xdfff)
          continue;
        auto bits = int(identifier(cp, true, 23)) +
                    2 * int(identifier(cp, false, 23)) +
                    4 * int(normalized({&cp, 1}));
        if (flags[cp] != '0' + bits)
          check(false, std::to_string(cp));
        ++scalars;
      }
    } else if (mode == "name") {
      int cp = 0;
      std::string word;
      if (!(std::cin >> cp) || std::cin.get() != ' ' ||
          !std::getline(std::cin, word))
        return 2;
      auto found = named_character(word);
      check(cp < 0 ? !found : found && *found == uint32_t(cp), word);
      ++names;
    } else if (mode == "nfc") {
      int expected = 0;
      std::string text;
      if (!(std::cin >> expected) || !std::getline(std::cin, text))
        return 2;
      std::vector<uint32_t> values;
      const char *pos = text.data();
      auto end = pos + text.size();
      while (pos < end) {
        if (*pos == ' ') {
          ++pos;
          continue;
        }
        uint32_t cp = 0;
        auto parsed = std::from_chars(pos, end, cp, 16);
        if (parsed.ec != std::errc{})
          return 2;
        values.push_back(cp);
        pos = parsed.ptr;
      }
      check(normalized(values) == bool(expected), text);
      ++sequences;
    } else
      return 2;
  }
  if (!std::cin.eof() || scalars != 0x110000 - 2048 || !names || !sequences)
    return 2;
  std::cout << scalars << " scalar values, " << names << " name checks, "
            << sequences << " NFC checks, " << failures << " mismatches\n";
  return failures != 0;
}
