/* cf-test
purpose = "Evaluate an explicit-specifier and bind the constructor argument through the same alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_explicit.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_explicit;
int main() {
  using Y = X<int>;
  return Y(42).n;
}
