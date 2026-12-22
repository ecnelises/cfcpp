/* cf-test
purpose = "Delegation evaluates the target first in a constant expression"
clauses = ["class.base.init","expr.const"]
mode = "run"
result = 42
*/
struct A {
  int n;
  constexpr A(int x) : n(x) {}
  constexpr A() : A(40) { n += 2; }
};
static_assert(A{}.n == 42);
int main() { return A{}.n; }
