/* cf-test
purpose = "Carry the class alias into a static member template with a distinct inner head."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_static_template.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_static_template;
int main() {
  using Y = X<int>;
  return Y::f(0);
}
