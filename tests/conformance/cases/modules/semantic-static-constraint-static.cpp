/* cf-test
purpose = "A static method accesses a class constant without an implicit object."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_static.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_static;
int main() {
  using A = X<4>;
  return A::f();
}
