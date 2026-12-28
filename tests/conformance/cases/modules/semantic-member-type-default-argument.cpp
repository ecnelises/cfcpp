/* cf-test
purpose = "Resolve a member alias in a parameter and its default argument."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_default_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_default_argument;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
