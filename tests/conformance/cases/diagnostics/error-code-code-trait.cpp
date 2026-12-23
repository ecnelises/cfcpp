/* cf-test
purpose = "Do not enable code assignment for an unregistered enumeration."
clauses = ["syserr.errcode.modifiers"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <system_error>
#include <string>
enum class E { x };
int main() {
  std::error_code e;
  e = E::x; // cf-fail
}
