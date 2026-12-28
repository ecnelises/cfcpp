/* cf-test
purpose = "Bind both array members to the full type of the shared alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_arrays.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_arrays;
int main() {
  using Y = X<int>;
  Y y{{1, 20}, {21, 1}};
  return y.a[1] + y.b[0] + 1;
}
