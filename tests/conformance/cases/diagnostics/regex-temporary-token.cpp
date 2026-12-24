/* cf-test
purpose = "Reject a token iterator retaining a temporary expression."
clauses = ["re.tokiter.cnstr"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <regex>
int main() {
  const char *s = "abc";
  std::cregex_token_iterator i(s, s + 3, std::regex("a"), {0, 1}); // cf-fail
}
