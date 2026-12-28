/* cf-test
purpose = "Prefer the refined constraint with a class alias even when declared first."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_reversed.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_reversed;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
