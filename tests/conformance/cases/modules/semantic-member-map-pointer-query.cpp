/* cf-test
purpose = "The size of an imported pointer alias retains the pointee position."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_pointer_query.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_pointer_query;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
