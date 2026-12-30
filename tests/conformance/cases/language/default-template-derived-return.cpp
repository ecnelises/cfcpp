/* cf-test
purpose = "Keep inherited default initialization independent of declaration order."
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
  D(int, int);
  using B::B;
};
int take(D d) { return d.n; }
int main() { return take({}); }
