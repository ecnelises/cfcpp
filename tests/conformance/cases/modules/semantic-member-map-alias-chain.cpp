/* cf-test
purpose = "Normalize a chain of member aliases in declaration order."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_chain;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
