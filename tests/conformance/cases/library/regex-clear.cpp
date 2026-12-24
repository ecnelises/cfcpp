/* cf-test
purpose = "Clear groups omitted in the final repetition and restore the previous capture on backtracking."
clauses = ["re.grammar", "re.results.acc"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;

int main() {
  cmatch m;
  if (!regex_match("zaacbbbcac", m, regex("(z)((a+)?(b+)?(c))*")))
    return 1;
  if (m[2] != "ac" || m[3] != "a" || m[4].matched || m[5] != "c")
    return 2;
  if (!regex_match("abba", m, regex("((a)|(b))*a")))
    return 3;
  if (m[1] != "b" || m[2].matched || m[3] != "b")
    return 4;
  if (!regex_match("aa", m, regex("(a?)*")) || m[1] != "a")
    return 5;
  if (!regex_match("", m, regex("(a?){2,}")) || !m[1].matched || m[1].length())
    return 6;
  return 42;
}
