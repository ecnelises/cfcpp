/* cf-test
purpose = "Default-initialize nested subobjects through a constructor with a trailing constraint."
clauses = ["class.default.ctor", "temp.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int>
  B(T a = 42) noexcept
    requires(sizeof(T) == sizeof(int))
      : n(a) {}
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
  D d;
  H h;
  C c;
  return d.n + h.b.n + c.h.b.n + c.d.n - 126;
}
