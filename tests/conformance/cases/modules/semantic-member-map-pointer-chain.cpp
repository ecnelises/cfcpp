/* cf-test
purpose = "Compose an imported chain in the order of its declarations."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_pointer_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_pointer_chain;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
