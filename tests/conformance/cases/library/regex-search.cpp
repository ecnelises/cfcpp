/* cf-test
purpose = "Return exact subranges and clear the previous match on failure."
clauses = ["re.alg.match", "re.alg.search", "re.results.acc", "re.results.state"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::regex word("(ab)|(cd)");
  std::cmatch m;
  const char *s = "xaby";
  if (!std::regex_search(s, m, word))
    return 1;
  if (m.size() != 3 || !m.ready() || m.str() != "ab" || m.prefix() != "x" ||
      m.suffix() != "y")
    return 2;
  if (!m[1].matched || m[2].matched || m[2].first != s + 4 ||
      m.position(2) != 4)
    return 3;
  if (std::regex_match(s, m, word) || !m.ready() || !m.empty())
    return 4;
  if (!std::regex_match(std::string("ab"), word))
    return 5;
  std::string str = "xcd";
  std::smatch result;
  if (!std::regex_search(str, result, word) || result.position() != 1 ||
      result.str(2) != "cd")
    return 6;
  if (!std::regex_search(str.cbegin(), str.cend(), word))
    return 7;
  if (!std::regex_search("ab", word))
    return 8;
  return 42;
}
