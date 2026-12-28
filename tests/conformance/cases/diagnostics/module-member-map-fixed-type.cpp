/* cf-test
purpose = "An alias of long and the distinct type int must not identify the same imported atom."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_bad_fixed_type.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_member_map_bad_fixed_type;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
