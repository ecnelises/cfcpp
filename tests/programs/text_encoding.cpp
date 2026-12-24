#include <cstdio>
#include <string_view>
#include <text_encoding>

using E = std::text_encoding;

// Walk the assigned ranges independently of the library's index.
bool registered(int i) {
  return (i >= 3 && i <= 32) || (i >= 35 && i <= 106) ||
         (i >= 109 && i <= 119) || (i >= 1000 && i <= 1021) ||
         (i >= 2000 && i <= 2109) || (i >= 2250 && i <= 2260);
}

bool alternate(const char *p, E::id id) {
  char name[64]{};
  int i = 0;
  bool number = false;
  while (*p) {
    char c = *p++;
    bool digit = c >= '0' && c <= '9';
    bool lower = c >= 'a' && c <= 'z';
    bool upper = c >= 'A' && c <= 'Z';
    if (!digit && !lower && !upper)
      continue;
    if (i < 61 && digit && !number)
      name[i++] = '0';
    if (i == 63)
      return true;
    name[i++] = lower   ? static_cast<char>(c - 'a' + 'A')
                : upper ? static_cast<char>(c - 'A' + 'a')
                        : c;
    number = digit;
  }
  return E(name) == id;
}

int main() {
  int encodings = 0, names = 0;
  for (int i = 3; i <= 2260; ++i) {
    if (!registered(i))
      continue;
    auto id = static_cast<E::id>(i);
    E value(id);
    auto aliases = value.aliases();
    if (aliases.empty() || std::string_view(aliases.front()) != value.name())
      return 1;
    for (auto it = aliases.begin(); it != aliases.end(); ++it) {
      std::string_view name = *it;
      if (name.empty() || name.size() > E::max_name_length)
        return 2;
      for (auto j = aliases.begin(); j != it; ++j)
        if (name == *j)
          return 3;
      E parsed(name);
      if (parsed != value || parsed.mib() != id || name != parsed.name() ||
          std::hash<E>{}(parsed) != std::hash<E>{}(value) ||
          !alternate(*it, id)) {
        std::printf("invalid alias %d %s\n", i, *it);
        return 4;
      }
      ++names;
    }
    ++encodings;
  }
  std::printf("%d registered encodings and %d names\n", encodings, names);
}
