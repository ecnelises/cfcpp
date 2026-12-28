/* cf-test
purpose = "Test a member operand in the right arm of a disjunction."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_disjunction.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_disjunction;
int main() {
  using A = X<4>;
  return A{}.f();
}
