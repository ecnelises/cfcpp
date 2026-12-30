/* cf-test
purpose = "A derived constructor can invoke a protected constructor template of its direct base."
clauses = ["class.default.ctor", "class.access.base"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;

protected:
  template<class T = int> B() : n(42) {}

public:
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
  E e{};
  return e.n;
}
