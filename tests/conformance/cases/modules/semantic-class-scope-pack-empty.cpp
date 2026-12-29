/* cf-test
purpose = "Even an empty expansion identifies the parameter pack in the written head."
clauses = ["module.import", "temp.constr.atomic", "temp.variadic"]
units = ["units/semantic_class_scope_pack_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pack_empty;
int main() {
  using R = X<int>;
  return R{}.f();
}
