/* cf-test
purpose = "Fold sizeof when the saved alias denotes a fixed type."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_alias_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_alias_fixed;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
