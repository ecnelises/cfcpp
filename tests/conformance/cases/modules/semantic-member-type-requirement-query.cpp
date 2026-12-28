/* cf-test
purpose = "Use a class alias as the type of the local parameter queried by a nested requirement."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_requirement_query.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_requirement_query;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
