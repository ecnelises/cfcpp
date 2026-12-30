/* cf-test
purpose = "Preserve a base default alongside inherited list and derived two-argument constructors."
clauses = ["class.default.ctor", "over.match.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  B() : n(42) {}
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
  D(int, int);
};
int main() {
  D d{};
  return d.n;
}
