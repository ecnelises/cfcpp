/* cf-test
purpose = "A named dependent constant differs from the result of its initializer even after import."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_bad_fixed_value.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_bad_fixed_value;
int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
