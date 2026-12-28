/* cf-test
purpose = "An alias of a non-const lvalue reference cannot bind a temporary."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_references.cppm"]
mode = "diagnose"
code = "E.type.reference"
*/
import semantic_member_type_bad_references;
int main() {
  using Y = X<int>;
  Y y{1, 2}; // cf-fail
  return 42;
}
