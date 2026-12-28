/* cf-test
purpose = "Apply const to the pointer introduced by an earlier alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_qualified.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_qualified;
int main() {
  using Y = X<int>;
  int a = 12, b = 30;
  Y y{&a, &b};
  return *y.a + *y.b;
}
