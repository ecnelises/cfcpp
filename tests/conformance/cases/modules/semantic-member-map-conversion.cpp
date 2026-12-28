/* cf-test
purpose = "Compare class aliases while selecting a constrained conversion function."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_conversion;
int main() {
  using Y = X<int>;
  return Y{};
}
