/* cf-test
purpose = "Compare the class alias against the member template parameter at their own positions."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_template.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_type_bad_template;
int main() {
  using Y = X<long long>;
  return Y{}.f(42); // cf-fail
}
