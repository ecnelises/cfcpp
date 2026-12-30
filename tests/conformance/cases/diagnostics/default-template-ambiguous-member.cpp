/* cf-test
purpose = "Ambiguous default constructor templates delete the implicit default constructor of the containing class."
clauses = ["class.default.ctor", "class.base.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B(T value = 42) : n(value) {}
  template<class U = char> B(U * = nullptr) : n(42) {}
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
  C c; // cf-fail
  return c.b.n;
}
