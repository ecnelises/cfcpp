/* cf-test
purpose = "A typedef referring to a class parameter is still dependent in the member template."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_bad_typedef.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_member_map_bad_typedef;
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
