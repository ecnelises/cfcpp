/* cf-test
purpose = "Return stable capture iterators into a bidirectional list."
clauses = ["re.alg.search", "re.results.form"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <regex>
int main() {
  std::list<char> s{'a', '2', '9', '3', 'x'};
  std::match_results<std::list<char>::iterator> m;
  if (!std::regex_search(s.begin(), s.end(), m, std::regex("(\\d+)(?=x)")))
    return 1;
  if (m.position(1) != 1 || m[1] != "293" || m.prefix() != "a" ||
      m.suffix() != "x")
    return 2;
  if (m.format(std::string("$1$&")) != "293293")
    return 3;
  return 42;
}
