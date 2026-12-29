/* cf-test
purpose = "Recover a qualified alias denoting the enclosing class itself."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_qualifier.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_qualifier;
int main() {
  using R = X<int, int>;
  return R{}.f();
}
