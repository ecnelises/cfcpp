/* cf-test
purpose = "An inherited default template remains usable alongside a derived constructor of different arity."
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
  D(int, int);
};
int main() {
  D d{};
  return d.n;
}
