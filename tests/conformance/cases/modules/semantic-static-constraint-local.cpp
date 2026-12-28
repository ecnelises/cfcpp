/* cf-test
purpose = "Bind the earlier static member even with no namespace declaration."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_local.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_local;
int main() {
  using A = X<4>;
  return A{}.f();
}
