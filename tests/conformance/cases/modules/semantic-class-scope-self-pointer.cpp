/* cf-test
purpose = "A pointer alias of the const current specialization keeps the pointee qualification."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_pointer;
int main() {
  using R = X<int, int>;
  return R{}.f();
}
