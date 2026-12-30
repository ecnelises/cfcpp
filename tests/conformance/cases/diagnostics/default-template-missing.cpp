/* cf-test
purpose = "A non-default constructor template cannot create a zero-argument overload."
clauses = ["over.match.list", "class.default.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <initializer_list>
struct B {
  int n = 42;
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
  template<class T> D(T t) : B({1}) {}
};
int main() {
  D d; // cf-fail
  return d.n;
}
