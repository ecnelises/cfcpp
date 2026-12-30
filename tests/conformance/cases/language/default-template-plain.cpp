/* cf-test
purpose = "Value-initialize from an empty list through a constructor template with a default type."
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
