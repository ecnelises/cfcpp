/* cf-test
purpose = "Distinct class operands can convert to arithmetic types of different ranks"
clauses = ["expr.cond","over.built"]
mode = "run"
result = 42
*/
struct A {
  constexpr operator int() const { return 42; }
};
struct B {
  constexpr operator long() const { return 7; }
};
static_assert(sizeof(true ? A{} : B{}) == sizeof(long));
int main() { return true ? A{} : B{}; }
