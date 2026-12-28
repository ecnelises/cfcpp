/* cf-test
purpose = "Fold a fixed constexpr initializer when ordering methods from an interface."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_fixed;
int main() {
  using Y = X<4>;
  return Y{}.f();
}
