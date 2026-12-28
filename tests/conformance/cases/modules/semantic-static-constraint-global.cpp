/* cf-test
purpose = "Keep the qualified global name distinct from an unqualified member in the same expression."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_global.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_global;
int main() {
  using A = X<4>;
  return A{}.f();
}
