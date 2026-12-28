/* cf-test
purpose = "An ordinary static function compares the original type of the class alias."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_static.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_static;
int main() {
  using Y = X<int>;
  return Y::f(0);
}
