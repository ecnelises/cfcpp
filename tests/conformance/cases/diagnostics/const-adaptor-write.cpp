/* cf-test
purpose = "Reject assignment through an iterator whose dereference result is a const lvalue"
clauses = ["const.iterators.ops","expr.ass"]
mode = "diagnose"
years = [23,26]
code = "E.type.modify"
[cxx26]
clauses = ["const.iterators.ops","expr.assign"]
*/
#include <iterator>
int main() {
  int n = 0;
  auto i = std::make_const_iterator(&n);
  *i = 1; // cf-fail
  return 0;
}
