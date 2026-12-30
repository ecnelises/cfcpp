/* cf-test
purpose = "A constructor template can default both its type and its function parameter."
clauses = ["over.match.list", "class.default.ctor"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B(T value = 42) : n(value) {}
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
};
struct E : B {
  using B::B;
  E(int, int);
};
struct C {
  B b;
};
int main() {
  B b{};
  return b.n;
}
