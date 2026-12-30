/* cf-test
purpose = "Reject default construction of a derived class with a deleted base constructor template."
clauses = ["class.default.ctor", "class.base.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B() = delete;
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
};
struct H {
  B b;
  H() = default;
};
struct C {
  H h;
  D d;
};
int main() {
  D d; // cf-fail
  H h;
  C c;
  return d.n + h.b.n + c.h.b.n + c.d.n - 126;
}
