/* cf-test
purpose = "A nested requirement can make a member unavailable after alias substitution."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_requirement.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_type_bad_requirement;
int main() {
  using Y = X<long long>;
  return Y{}.f(); // cf-fail
}
