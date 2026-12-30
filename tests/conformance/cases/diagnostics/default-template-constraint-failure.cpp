/* cf-test
purpose = "An unsatisfied base constructor constraint deletes the derived default."
clauses = ["class.default.ctor", "temp.deduct"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int>
    requires(sizeof(T) != sizeof(int))
  B() noexcept {}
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
