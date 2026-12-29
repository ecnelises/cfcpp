/* cf-test
purpose = "A pointer alias selected through the injected name preserves its dependent pointee."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_member_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_member_pointer;
int main() {
  using R = X<int, int>;
  return R{}.f();
}
