#include <cstdio>
#include <regex>
#include <string>

int main() {
  using namespace std;
  namespace rc = std::regex_constants;
  string data(1048576, 'a');
  data.push_back('b');
  smatch m;
  regex long_run("a+ab");
  if (!regex_match(data, m, long_run) || m.length() != 1048577)
    return 1;
  if (!regex_match(data, regex("a+?b")))
    return 2;
  string prefix(4096, 'a');
  prefix.append("b(c?)");
  if (!regex_search(data, m, regex(prefix, rc::optimize)) ||
      m.position() != 1044480 || m[1].length() || !m[1].matched)
    return 3;
  regex counted("a{1000000000}");
  if (regex_search(data, counted))
    return 4;
  try {
    regex expensive("(a|aa)*b");
    if (regex_match(string(64, 'a'), expensive))
      return 5;
    return 6;
  } catch (const regex_error &e) {
    if (e.code() != rc::error_complexity)
      return 7;
  }
  try {
    regex deep(string(129, '(') + string(129, ')'));
    return 8;
  } catch (const regex_error &e) {
    if (e.code() != rc::error_space)
      return 9;
  }
  if (!regex_match("aab", long_run))
    return 10;
  std::puts("1048577 characters and two resource limits");
}
