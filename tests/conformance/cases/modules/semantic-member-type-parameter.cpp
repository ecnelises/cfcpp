/* cf-test
purpose = "A method parameter hides a same-named type alias in a size query."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_parameter.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_parameter;
int main() {
  using Y = X<int>;
  return Y{}.f(99);
}
