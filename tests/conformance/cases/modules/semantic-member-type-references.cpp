/* cf-test
purpose = "Both data members retain the reference type of their shared alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_references.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_references;
int main() {
  using Y = X<int>;
  int a = 1, b = 2;
  Y y{a, b};
  y.a = 40;
  return a + y.b;
}
