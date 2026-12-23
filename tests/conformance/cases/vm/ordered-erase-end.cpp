/* cf-test
purpose = "Reject erasure of the past-the-end map iterator."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <map>
int main() {
  std::map<int, int> m;
  m.erase(m.end()); // cf-fail
}
