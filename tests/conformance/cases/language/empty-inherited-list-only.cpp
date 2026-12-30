/* cf-test
purpose = "A class with a user-declared constructor and no default can use an inherited list constructor."
clauses = ["class.default.ctor", "over.match.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n;
  B(std::initializer_list<int>) : n(42) {}
};
struct D : B {
  using B::B;
  D(int) : B({1}) {}
};
int main() {
  D d{};
  return d.n;
}
