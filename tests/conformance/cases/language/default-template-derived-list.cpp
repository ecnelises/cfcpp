/* cf-test
purpose = "An inherited default constructor template precedes a derived initializer-list constructor."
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
  D(std::initializer_list<int> l) : B(l) { n = 3; }
};
int main() {
  D d{};
  return d.n;
}
