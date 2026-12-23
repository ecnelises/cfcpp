/* cf-test
purpose = "The member pointer binding requires a non-null object pointer"
clauses = ["func.wrap.ref.ctor"]
mode = "vm-ub"
years = [26]
code = "E.vm.ub.precondition"
*/
#include <functional>
struct X {
  int n;
};
int main() {
  X *p = nullptr;
  std::function_ref<int()> f(std::cw<&X::n>, p); // cf-fail
  return 0;
}
