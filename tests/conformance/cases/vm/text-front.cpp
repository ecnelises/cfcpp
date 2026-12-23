/* cf-test
purpose = "Require a nonempty string for front()."
clauses = ["string.access"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
int main() {
  std::string s;
  return s.front(); // cf-fail
}
