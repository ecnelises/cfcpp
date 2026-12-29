/* cf-test
purpose = "Resolve the current template-id through its own namespace."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_namespace_head.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_namespace_head;
int main() {
  using R = N::X<int, int>;
  return R{}.f();
}
