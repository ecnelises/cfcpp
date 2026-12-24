/* cf-test
purpose = "Limit nested captures to the final match of their parent and prefer a participating empty group."
clauses = ["re.synopt", "re.alg.match", "re.results.acc"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  cmatch m;
  if (!regex_match("ab", m, regex("((a)|(b))*", rc::extended)))
    return 1;
  if (m[1] != "b" || m[2].matched || m[3] != "b")
    return 2;
  if (!regex_match("", m, regex("(a?)*", rc::extended)))
    return 3;
  if (!m[1].matched || m[1].length())
    return 4;
  if (!regex_match("", m, regex("(a?)*")) || m[1].matched)
    return 5;
  return 42;
}
