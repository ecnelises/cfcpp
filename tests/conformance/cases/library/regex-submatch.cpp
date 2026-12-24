/* cf-test
purpose = "Compare a participating and absent group with characters, strings and each other."
clauses = ["re.submatch", "re.submatch.members", "re.submatch.op"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
#include <sstream>
int main() {
  constexpr std::csub_match un;
  static_assert(!un.matched && !un.first && !un.second);
  std::csub_match m, n;
  const char *s = "ab";
  m.first = s;
  m.second = s + 2;
  m.matched = true;
  std::string str = m;
  if (m != "ab" || !(n < m) || !(m < "bb") || !(str == m) || !("ab" == m) ||
      !(m > 'a') || !('a' < m))
    return 1;
  if (m.length() != 2 || str != "ab" || n != "")
    return 2;
  std::ostringstream stream;
  stream << m;
  if (stream.str() != "ab")
    return 3;
  m.swap(n);
  return m.matched || n != str ? 4 : 42;
}
