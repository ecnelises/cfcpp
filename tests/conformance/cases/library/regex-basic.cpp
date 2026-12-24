/* cf-test
purpose = "Recognize escaped grouping, intervals and references in basic syntax."
clauses = ["re.synopt", "re.alg.match"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  cmatch m;
  regex e("^\\([[:alpha:]]\\{2,3\\}\\)+\\1$", rc::basic);
  if (!regex_match("abc+abc", m, e) || m[1] != "abc")
    return 1;
  if (regex_match("ab+abc", e))
    return 2;
  if (!regex_match("a|b()?", regex("a|b()?", rc::basic)))
    return 3;
  if (!regex_match("]", regex("[]-]", rc::basic)))
    return 4;
  if (!regex_match("*a", regex("*a", rc::basic)))
    return 5;
  try {
    regex invalid("\\(a\\1\\)", rc::basic);
    return 6;
  } catch (const regex_error &e) {
    return e.code() == rc::error_backref ? 42 : 7;
  }
}
