/* cf-test
purpose = "A member template must not merge two equal-valued enclosing type positions."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_member_positions.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_member_positions;
int main() {
  using Y = X<int, int>;
  return Y{}.f(0); // cf-fail
}
