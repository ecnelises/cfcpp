/* cf-test
purpose = "Reject integer initializers for pointer fields declared through an alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_pointers.cppm"]
mode = "diagnose"
code = "E.type.conversion"
*/
import semantic_member_type_bad_pointers;
int main() {
  using Y = X<int>;
  Y y{1, 2}; // cf-fail
  return 42;
}
