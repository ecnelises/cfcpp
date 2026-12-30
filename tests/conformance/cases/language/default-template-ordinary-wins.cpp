/* cf-test
purpose = "The implicit default inherited from a non-template base constructor wins over a derived template."
clauses = ["over.match.list", "class.default.ctor"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  explicit B(int v = 42) : n(v) {}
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
