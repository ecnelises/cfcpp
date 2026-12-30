/* cf-test
purpose = "Preserve phase one for a nonempty list after using an inherited default template."
clauses = ["over.match.list", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n;
  template<class T = int> B(T x = 42) noexcept : n(x) {}
  B(std::initializer_list<int> l) : n(1) {}
};
struct D : B {
  using B::B;
  D(int, int);
};
int main() {
  D a{};
  D b{1};
  return b.n == 1 ? a.n : 2;
}
