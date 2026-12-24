/* cf-test
purpose = "Reject a match iterator retaining a temporary expression."
clauses = ["re.regiter.cnstr"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <regex>
int main() {
  const char *s = "abc";
  std::cregex_iterator i(s, s + 3, std::regex("a")); // cf-fail
}
