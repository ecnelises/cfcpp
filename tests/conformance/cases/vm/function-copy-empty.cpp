/* cf-test
purpose = "An empty qualified function wrapper has no callable target"
clauses = ["func.wrap.copy.inv"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <functional>
int main() {
  std::copyable_function<void()> f;
  f(); // cf-fail
  return 0;
}
