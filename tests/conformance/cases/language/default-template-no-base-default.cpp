/* cf-test
purpose = "Select the declared list constructor if there is no default constructor."
clauses = ["over.match.list", "dcl.init.list"]
mode = "run"
result = 3
*/
#include <initializer_list>
struct B {
  int n = 42;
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
