/* cf-test
purpose = "Keep a second initializer fixed even when the first depends on a template argument."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_list_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_list_fixed;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
