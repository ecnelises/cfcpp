/* cf-test
purpose = "A fixed alias in the current class can normalize to the fixed type."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_fixed_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_fixed_alias;
int main() {
  using R = X<int, int>;
  return R{}.f();
}
