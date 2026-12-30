/* cf-test
purpose = "Select a satisfied default constructor template before a list constructor."
clauses = ["over.match.list", "temp.deduct"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int>
    requires(sizeof(T) == 4)
  B() : n(42) {}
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
