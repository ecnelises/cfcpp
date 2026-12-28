/* cf-test
purpose = "Convert a boolean static member to the integral concept parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_boolean.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_boolean;
int main() {
  using A = X<4>;
  return A{}.f();
}
