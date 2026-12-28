/* cf-test
purpose = "Members that initialize each other in sequence retain distinct declaration identities."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_bad_distinct.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_bad_distinct;
int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
