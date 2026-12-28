/* cf-test
purpose = "Recognize the alias of the enclosing type while ordering copy constructors."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_copy.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_copy;
int main() {
  using Y = X<int>;
  Y x;
  return Y(x).result;
}
