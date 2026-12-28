/* cf-test
purpose = "An earlier alias can appear in a nested class specialization defining a later one."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_chain_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_chain_argument;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
