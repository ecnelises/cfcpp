/* cf-test
purpose = "Reject a nonzero assignment through operator[] at size()."
clauses = ["string.access"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <string>
int main() {
  std::string a = "hey";
  a[a.size()] = 'x'; // cf-fail
  return 1;
}
