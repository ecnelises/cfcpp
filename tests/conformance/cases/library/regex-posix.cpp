/* cf-test
purpose = "Resolve a leftmost-longest tie by earlier subexpressions and preserve ordered alternatives in ECMAScript."
clauses = ["re.synopt", "re.alg.search", "re.alg.match"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  cmatch m;
  if (!regex_search("zaab", m, regex("(a|aa)(a?)", rc::extended)))
    return 1;
  if (m.position() != 1 || m[1] != "aa" || m[2] != "" || !m[2].matched)
    return 2;
  if (!regex_search("zaab", m, regex("(a|aa)(a?)")) || m[1] != "a" ||
      m[2] != "a")
    return 3;
  if (!regex_search("zzab", m, regex("a|ab", rc::extended)) || m[0] != "ab")
    return 4;
  if (!regex_search("zzab", m, regex("a|ab")) || m[0] != "a")
    return 5;
  if (!regex_match("ab", m, regex("a|ab")) || m[0] != "ab")
    return 6;
  return 42;
}
