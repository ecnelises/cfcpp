/* cf-test
purpose = "Preserve the base default when the derived class declares a converting constructor template."
clauses = ["over.match.list", "class.default.ctor"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  B() = default;
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
  template<class T> D(T t) : B({1}) {}
};
int main() {
  D d{};
  return d.n;
}
