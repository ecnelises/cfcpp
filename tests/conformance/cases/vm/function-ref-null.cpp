/* cf-test
purpose = "A null function pointer violates the pointer constructor precondition"
clauses = ["func.wrap.ref.ctor"]
mode = "vm-ub"
years = [26]
code = "E.vm.ub.precondition"
*/
#include <functional>
int main() {
  int (*p)() = nullptr;
  std::function_ref<int()> f = p; // cf-fail
  return 0;
}
