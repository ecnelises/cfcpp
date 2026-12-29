/* cf-test
purpose = "An injected name denotes the same concept argument as its full template-id."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_id.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_id;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
