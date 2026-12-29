/* cf-test
purpose = "A nested template argument can be the injected name of the importing specialization."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_nested;
int main() {
  using R = X<int, int>;
  return R{}.f();
}
