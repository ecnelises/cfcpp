/* cf-test
purpose = "Direct-list-initialization accepts an explicit default constructor template."
clauses = ["over.match.list", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> explicit B() : n(42) {}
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
