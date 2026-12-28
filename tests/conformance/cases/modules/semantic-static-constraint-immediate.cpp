/* cf-test
purpose = "Substitute a static constant when selecting an immediate method."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_immediate.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_immediate;
int main() {
  using A = X<4>;
  static_assert(A{}.f() == 42);
  return 42;
}
