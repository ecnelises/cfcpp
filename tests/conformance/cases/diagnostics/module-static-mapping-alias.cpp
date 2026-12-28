/* cf-test
purpose = "A saved static initializer retains the dependence of a type alias."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_bad_alias.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_bad_alias;
int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
