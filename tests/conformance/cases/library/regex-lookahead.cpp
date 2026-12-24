/* cf-test
purpose = "Commit successful positive lookahead and discard failed assertions and captures."
clauses = ["re.grammar", "re.alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;

int main() {
  cmatch m;
  if (!regex_search("baaabac", m, regex("(?=(a+))a*b\\1")))
    return 1;
  if (m.position() != 3 || m[0] != "aba" || m[1] != "a")
    return 2;
  if (!regex_match("ba", m, regex("(?!(a))b\\1a")) || m[1].matched)
    return 3;
  if (!regex_match("ab", m, regex("(?:(?=(a))ac|ab)")) || m[1].matched)
    return 4;
  if (!regex_search("abc", m, regex("(?=a(?=(b))b)c|(?=a(b))")))
    return 5;
  if (m.length() != 0 || m[1].matched || m[2] != "b" || m.position(2) != 1)
    return 6;
  return 42;
}
