/* cf-test
purpose = "Prefer default construction over an inherited initializer-list constructor."
clauses = ["class.default.ctor", "over.match.list"]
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
int main() {
  D d{};
  return d.n;
}
