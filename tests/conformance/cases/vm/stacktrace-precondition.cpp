/* cf-test
purpose = "A frame number must designate an existing entry."
clauses = ["stacktrace.basic.obs"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <stacktrace>
int main() {
  std::stacktrace s;
  return bool(s[0]); // cf-fail
}
