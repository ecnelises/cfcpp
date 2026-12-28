/* cf-test
purpose = "A pointer made const through a chain of aliases cannot be reassigned."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_qualified.cppm"]
mode = "diagnose"
code = "E.type.modify"
*/
import semantic_member_type_bad_qualified;
int main() {
  using Y = X<int>;
  Y y{};
  y.a = nullptr; // cf-fail
  return 42;
}
