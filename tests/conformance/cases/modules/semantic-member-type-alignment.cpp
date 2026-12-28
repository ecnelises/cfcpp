/* cf-test
purpose = "Bind an alignment query to the member alias in a function body."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_alignment.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_alignment;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
