/* cf-test
purpose = "Reject the old owner after transferring a valid iterator."
clauses = ["forward.list.ops"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42}, r{2};
  auto p = r.begin();
  l.splice_after(l.before_begin(), r);
  r.insert_after(p, 2); // cf-fail
}
