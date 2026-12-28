/* cf-test
purpose = "A dependent declared type makes a literal initializer insufficient to establish identity."
clauses = ["module.import", "temp.constr.order", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_bad_member_type.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_bad_member_type;
int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
