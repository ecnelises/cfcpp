/* cf-test
purpose = "Keep the type parameter under a member typedef."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_typedef;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
