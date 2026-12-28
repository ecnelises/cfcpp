/* cf-test
purpose = "One missing member type defeats the complete expansion."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_member.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_member;
int main() {
  return test<Box<int>, int>(); // cf-fail
}
