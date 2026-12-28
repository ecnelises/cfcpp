/* cf-test
purpose = "Reject copy initialization when the alias makes a constructor explicit."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_explicit.cppm"]
mode = "diagnose"
code = "E.type.conversion"
*/
import semantic_member_type_bad_explicit;
int main() {
  using Y = X<int>;
  Y y = 42; // cf-fail
  return y.n;
}
