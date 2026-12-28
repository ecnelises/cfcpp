/* cf-test
purpose = "An alias-dependent false constraint removes an ordinary member from consideration."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_query.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_type_bad_query;
int main() {
  using Y = X<long long>;
  return Y{}.f(); // cf-fail
}
