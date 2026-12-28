/* cf-test
purpose = "Collapse a reference to a class typedef before forming the data member."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_collapse.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_collapse;
int main() {
  using Y = X<int>;
  int x = 0;
  Y y{x};
  y.a = 42;
  return x;
}
