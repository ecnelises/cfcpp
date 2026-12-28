/* cf-test
purpose = "Using an alias in a public signature does not grant the importer access to its name."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_access.cppm"]
mode = "diagnose"
code = "E.member.access"
*/
import semantic_member_type_bad_access;
int main() {
  using Y = X<int>;
  Y::Q n = 42; // cf-fail
  return n;
}
