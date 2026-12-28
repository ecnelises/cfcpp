/* cf-test
purpose = "The declared type alone determines sizeof of a member initialized by a dependent expression."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_object.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_object;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
