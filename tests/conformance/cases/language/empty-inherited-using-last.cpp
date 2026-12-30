/* cf-test
purpose = "Keep default construction independent of the order of the using-declaration and derived constructor."
clauses = ["class.default.ctor", "class.inhctor.init"]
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
  D(char) : B() {}
  using B::B;
};
int main() {
  D d{};
  return d.n;
}
