/* cf-test
purpose = "Compute an imported default member initializer through a type alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_initializer.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_initializer;
int main() {
  using Y = X<int>;
  return Y{}.n;
}
