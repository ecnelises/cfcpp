/* cf-test
purpose = "A typedef for a pointer and an array does not make the pointer field an integer."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_typedef.cppm"]
mode = "diagnose"
code = "E.type.conversion"
*/
import semantic_member_type_bad_typedef;
int main() {
  using Y = X<int>;
  Y y{42, {1, 1}}; // cf-fail
  return 42;
}
