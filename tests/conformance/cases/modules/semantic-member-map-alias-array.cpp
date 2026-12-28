/* cf-test
purpose = "Expand an alias to an array of an enclosing template parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_array.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_array;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
