/* cf-test
purpose = "The single-element erase iterator must be dereferenceable."
clauses = ["string.erase"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
int main() {
  std::string s = "abc";
  s.erase(s.end()); // cf-fail
}
