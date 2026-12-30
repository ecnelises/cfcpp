/* cf-test
purpose = "A deleted derived copy constructor does not suppress an inherited default template."
clauses = ["over.match.list", "class.inhctor.init"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B() : n(42) {}
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
  D(const D &) = delete;
};
int main() {
  D d{};
  return d.n;
}
