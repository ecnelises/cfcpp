/* cf-test
purpose = "Deduce the static constant type before checking the imported constraint."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_auto.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_auto;
int main() {
  using A = X<4>;
  return A{}.f();
}
