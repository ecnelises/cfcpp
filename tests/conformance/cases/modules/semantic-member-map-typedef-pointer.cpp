/* cf-test
purpose = "Apply the declarator of a pointer typedef to the enclosing parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_typedef_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_typedef_pointer;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
