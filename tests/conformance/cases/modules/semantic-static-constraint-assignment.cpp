/* cf-test
purpose = "Bind an earlier constant in the constraint of a defaulted assignment."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_assignment.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_assignment;
int main() {
  using A = X<4>;
  A a;
  A b;
  a.n = 42;
  b = a;
  return b.n;
}
