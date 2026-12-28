/* cf-test
purpose = "Reject a nonzero integer when an alias in the member signature denotes a pointer."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_indirect.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_type_bad_indirect;
int main() {
  using Y = X<int>;
  Y{}.f(42); // cf-fail
  return 42;
}
