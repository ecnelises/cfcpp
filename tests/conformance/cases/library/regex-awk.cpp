/* cf-test
purpose = "Apply awk escapes and grep line-separated alternatives in both POSIX dialects."
clauses = ["re.synopt", "re.alg.match", "re.alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  if (!regex_match("aa\t42", regex("\\141+[\\t][[:digit:]]+", rc::awk)))
    return 1;
  if (!regex_match("y+y", regex("x\ny+y", rc::grep)))
    return 2;
  if (!regex_match("yyy", regex("x\ny+", rc::egrep)))
    return 3;
  if (!regex_match("y", regex("x|y", rc::egrep)))
    return 4;
  if (!regex_match("x\ny", regex("x\ny", rc::extended)))
    return 5;
  if (!regex_match("\n", regex(".", rc::extended)))
    return 6;
  return 42;
}
