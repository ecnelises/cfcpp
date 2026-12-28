/* cf-test
purpose = "Class aliases refer to a particular parameter even if another parameter has the same instantiation."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_bad_alias_position.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_member_map_bad_alias_position;
int main() {
  using Y = X<int, int>;
  return Y{}.f(0); // cf-fail
}
