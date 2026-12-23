/* cf-test
purpose = "Reject extraction of the past-the-end multiset iterator."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
int main() {
  std::multiset<int> s{1};
  auto h = s.extract(s.end()); // cf-fail
}
