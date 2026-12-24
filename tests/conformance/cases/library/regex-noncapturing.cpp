/* cf-test
purpose = "Suppress reported subexpressions while retaining matching state for repeated captures."
clauses = ["re.synopt", "re.regex.operations", "re.alg.match"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  cmatch m;
  regex e("([a-z]+)-\\1", rc::nosubs | rc::icase | rc::optimize);
  if (e.mark_count() != 0 || !regex_match("Ada-ADA", m, e))
    return 1;
  if (m.size() != 1 || m[0] != "Ada-ADA" || m[1].matched)
    return 2;
  if (regex_match("Ada-Adam", e))
    return 3;
  return 42;
}
