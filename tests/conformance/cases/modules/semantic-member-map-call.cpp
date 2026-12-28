/* cf-test
purpose = "Bind the class alias when comparing non-template call operators."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_call.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_call;
int main() {
  using Y = X<int>;
  return Y{}(0);
}
