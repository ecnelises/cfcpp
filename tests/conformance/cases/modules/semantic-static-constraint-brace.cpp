/* cf-test
purpose = "A member with a braced constant initializer participates in satisfaction."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_brace.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_brace;
int main() {
  using A = X<4>;
  return A{}.f();
}
