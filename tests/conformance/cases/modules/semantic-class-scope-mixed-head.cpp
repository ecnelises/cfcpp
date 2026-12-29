/* cf-test
purpose = "Match all class arguments including a trailing integer."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_mixed_head.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_mixed_head;
int main() {
  using R = X<int, int, 4>;
  return R{}.f();
}
