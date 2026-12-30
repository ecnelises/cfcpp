/* cf-test
purpose = "A deleted default constructor template blocks list fallback."
clauses = ["over.match.list", "class.default.ctor"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B() = delete;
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
  B b{}; // cf-fail
  return b.n;
}
