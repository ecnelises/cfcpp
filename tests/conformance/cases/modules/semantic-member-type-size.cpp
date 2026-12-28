/* cf-test
purpose = "Bind a type query to the class alias in a method definition."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_size.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_size;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
