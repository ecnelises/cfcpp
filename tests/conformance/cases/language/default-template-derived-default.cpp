/* cf-test
purpose = "An explicitly defaulted derived constructor initializes the base using a constructor template."
clauses = ["over.match.list", "class.default.ctor"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B() : n(42) {}
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
  D() = default;
};
int main() {
  D d{};
  return d.n;
}
