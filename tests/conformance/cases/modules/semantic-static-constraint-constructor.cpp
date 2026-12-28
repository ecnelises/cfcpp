/* cf-test
purpose = "A true class constant makes the more constrained constructor eligible."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_constructor.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_constructor;
int main() {
  using A = X<4>;
  return A{}.n;
}
