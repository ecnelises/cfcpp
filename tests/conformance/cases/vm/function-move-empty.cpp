/* cf-test
purpose = "An empty qualified function wrapper has no callable target"
clauses = ["func.wrap.move.inv"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
*/
#include <functional>
int main() {
  std::move_only_function<void()> f;
  f(); // cf-fail
  return 0;
}
