/* cf-test
purpose = "A legal virtual call through a relocated secondary base must not widen the original pointer for unrelated arithmetic."
clauses = ["class.virtual", "expr.add", "expr.const"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
struct A { virtual constexpr int f() const { return 1; } };
struct B { virtual constexpr int g() const { return 2; } };
struct Both : A, B { constexpr int g() const override { return 42; } };
constexpr Both object;
constexpr const B *base = &object;
int main() {
  if (base->g() != 42) return 1;
  return base[-1].g(); // cf-fail
}
