/* cf-test
purpose = "Reject whole-string results referring to a temporary."
clauses = ["re.alg.match"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <regex>
int main() {
  std::smatch m;
  std::regex e("a");
  return std::regex_match(std::string("abc"), m, e); // cf-fail
}
