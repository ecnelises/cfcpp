/* cf-test
purpose = "Construct a return value from an empty list with a competing list constructor."
clauses = ["class.default.ctor", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n;
  B() : n(42) {}
  B(std::initializer_list<int>) : n(0) {}
};
struct D : B {
  using B::B;
};
D get() { return {}; }
int main() { return get().n; }
