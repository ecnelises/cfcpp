/* cf-test
purpose = "Bind a size query on a class alias for a dependent qualified type."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_dependent.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_dependent;
int main() {
  using Y = X<Base>;
  return Y{}.f();
}
