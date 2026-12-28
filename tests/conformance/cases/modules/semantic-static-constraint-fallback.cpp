/* cf-test
purpose = "An unrelated positive global value cannot enable an unsatisfied overload."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_fallback.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_fallback;
int main() {
  using A = X<0>;
  return A{}.f();
}
