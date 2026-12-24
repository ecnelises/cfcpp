/* cf-test
purpose = "Reject a capture into a temporary string."
clauses = ["re.alg.search"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <regex>
int main() {
  std::smatch m;
  std::regex e("a");
  return std::regex_search(std::string("abc"), m, e); // cf-fail
}
