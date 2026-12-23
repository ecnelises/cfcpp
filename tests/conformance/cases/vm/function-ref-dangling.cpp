/* cf-test
purpose = "Copying a borrowed view does not extend the lifetime of a local callable"
clauses = ["basic.life","func.wrap.ref.inv"]
mode = "vm-ub"
years = [26]
code = "E.vm.ub.lifetime"
*/
#include <functional>
struct X {
  int n;
  int operator()() {
    return n; // cf-fail
  }
};
std::function_ref<int()> make() {
  X x{42};
  return x;
}
int main() {
  auto f = make();
  return f();
}
