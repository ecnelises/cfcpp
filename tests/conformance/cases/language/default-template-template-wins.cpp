/* cf-test
purpose = "A derived constructor template takes precedence over an inherited template of the same form."
clauses = ["over.match.list", "class.inhctor.init"]
mode = "run"
result = 2
*/
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B() : n(42) {}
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
