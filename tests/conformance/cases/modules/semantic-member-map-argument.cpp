/* cf-test
purpose = "A nested template-id keeps the definition of an alias in its argument list."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_argument;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
