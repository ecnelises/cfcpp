/* cf-test
purpose = "A member alias for an enclosing parameter does not denote a fixed argument."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_bad_alias.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_member_map_bad_alias;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
