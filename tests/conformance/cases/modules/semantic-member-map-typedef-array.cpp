/* cf-test
purpose = "Keep the bound when comparing a member typedef for an array."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_typedef_array.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_typedef_array;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
