/* cf-test
purpose = "A temporary object cannot be bound to the lvalue receiver overload"
clauses = ["func.wrap.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.overload.none"
*/
#include <functional>
struct X {
  int n;
};
int main() {
  std::function_ref<int()> f(std::cw<&X::n>, X{42}); // cf-fail
  return f();
}
