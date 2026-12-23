/* cf-test
purpose = "An error condition does not directly initialize an error code."
clauses = ["syserr.errcode.constructors"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <system_error>
#include <string>
int main() {
  std::error_condition c;
  std::error_code e(c); // cf-fail
}
