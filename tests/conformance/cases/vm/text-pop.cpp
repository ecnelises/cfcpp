/* cf-test
purpose = "Require a nonempty string for pop_back()."
clauses = ["string.erase"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
int main() {
  std::string s;
  s.pop_back(); // cf-fail
}
