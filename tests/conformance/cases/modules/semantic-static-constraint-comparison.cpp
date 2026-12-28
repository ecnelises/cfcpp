/* cf-test
purpose = "Restore the static member operand of an equality in a trailing requirement."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_comparison.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_comparison;
int main() {
  using A = X<4>;
  return A{}.f();
}
