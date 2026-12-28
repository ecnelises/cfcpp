/* cf-test
purpose = "A class alias for an array supplies its bound to aggregate initialization."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_arrays.cppm"]
mode = "diagnose"
code = "E.sema"
*/
import semantic_member_type_bad_arrays;
int main() {
  using Y = X<int>;
  Y y{{1, 2, 3}, {4, 5}}; // cf-fail
  return 42;
}
