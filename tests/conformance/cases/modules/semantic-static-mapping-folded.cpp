/* cf-test
purpose = "Follow a constant initializer chain that is independent of the class arguments."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_folded.cppm"]
mode = "run"
result = 42
*/
import semantic_static_mapping_folded;
int main() {
  using Y = X<4>;
  return Y{}.f();
}
