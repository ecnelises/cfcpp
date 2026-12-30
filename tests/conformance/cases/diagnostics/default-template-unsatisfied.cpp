/* cf-test
purpose = "Do not use an inherited list constructor after the base default constraint is unsatisfied."
clauses = ["over.match.list", "temp.deduct"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int>
    requires(sizeof(T) == 0)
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
  E e{}; // cf-fail
  return e.n;
}
