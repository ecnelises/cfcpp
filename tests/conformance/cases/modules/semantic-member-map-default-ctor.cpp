/* cf-test
purpose = "Normalize the class alias in constraints of default constructors."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_default_ctor.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_default_ctor;
int main() {
  using Y = X<int>;
  return Y().result;
}
