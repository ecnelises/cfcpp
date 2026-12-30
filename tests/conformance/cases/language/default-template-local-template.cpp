/* cf-test
purpose = "Only the derived template provides zero-argument construction."
clauses = ["over.match.list", "class.default.ctor"]
mode = "run"
result = 2
*/
#include <initializer_list>
struct B {
  int n = 42;
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
  template<class T = int> D() : B({1}) { n = 2; }
};
int main() {
  D d{};
  return d.n;
}
