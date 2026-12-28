/* cf-test
purpose = "Determine a bit-field width from a query on the enclosing class alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_width.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_width;
int main() {
  using Y = X<int>;
  Y y{14};
  return y.n * 3;
}
