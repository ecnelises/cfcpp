/* cf-test
purpose = "Keep a dependent initializer through a second static declaration."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_bad_indirect.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_bad_indirect;
int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
