/* cf-test
purpose = "Reject member initialization when the default constructor template cannot deduce an argument."
clauses = ["class.default.ctor", "temp.deduct"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T> B() : n(42) {}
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
