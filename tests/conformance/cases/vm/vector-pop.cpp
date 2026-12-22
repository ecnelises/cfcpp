/* cf-test
purpose = "Reading through a pointer to a popped element is invalid while the allocation still exists."
clauses = ["basic.life","vector.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <vector>
int main() {
  std::vector<int> v;
  v.push_back(42);
  auto p=v.data();
  v.pop_back();
  return *p; // cf-fail
}
