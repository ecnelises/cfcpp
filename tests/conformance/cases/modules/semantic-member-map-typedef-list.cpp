/* cf-test
purpose = "Share only the type specifiers of two typedef declarators in a class."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_typedef_list.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_typedef_list;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
