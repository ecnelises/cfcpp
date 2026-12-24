// Keep each probe short enough to encode both endpoints in a pair of bytes.
#include <cstdio>
#include <cstring>
#include <regex>
#include <string>
#include <vector>

static bool read_line(char *line) {
  if (!std::fgets(line, 128, stdin))
    return false;
  auto end = std::strlen(line);
  if (!end || line[end - 1] != '\n')
    return false;
  line[end - 1] = 0;
  return true;
}

static void emit(const std::smatch &m) {
  std::putchar('/');
  for (std::size_t i = 0; i < m.size(); ++i) {
    if (m[i].matched) {
      std::putchar('A' + m.position(i));
      std::putchar('A' + m.position(i) + m.length(i));
    } else {
      std::putchar('-');
      std::putchar('-');
    }
  }
}

int main() {
  char line[128];
  std::vector<std::string> inputs;
  while (read_line(line) && line[0] != '#')
    inputs.emplace_back(line);
  while (read_line(line)) {
    std::regex pattern(line);
    for (const auto &s : inputs) {
      std::smatch full;
      auto found = std::regex_match(s, full, pattern);
      if (!full.ready() || found == full.empty())
        return 1;
      emit(full);
      std::sregex_iterator i(s.begin(), s.end(), pattern), last;
      auto previous = s.begin();
      for (; i != last; ++i) {
        if (i->prefix().first != previous ||
            i->prefix().second != (*i)[0].first ||
            i->suffix().first != (*i)[0].second ||
            i->suffix().second != s.end())
          return 2;
        emit(*i);
        previous = (*i)[0].second;
      }
      std::putchar('\n');
    }
  }
}
