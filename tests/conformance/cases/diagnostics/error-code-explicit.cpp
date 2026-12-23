/* cf-test
purpose = "The boolean conversion of an error code is explicit."
clauses = ["syserr.errcode.observers"]
mode = "diagnose"
code = "E.type.conversion"
*/
#include <system_error>
#include <string>
int main() {
  std::error_code e;
  bool b = e; // cf-fail
  return b;
}
