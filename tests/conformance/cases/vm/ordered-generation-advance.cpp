/* cf-test
purpose = "Reject advancing an iterator to an extracted and reinserted key."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
#include <utility>
int main() {
  std::multiset<int> s{1, 2};
  auto p = s.begin();
  auto h = s.extract(p);
  s.insert(std::move(h));
  ++p; // cf-fail
}
