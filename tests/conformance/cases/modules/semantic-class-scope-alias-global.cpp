/* cf-test
purpose = "A leading global qualifier does not change the mapping of the current class specialization."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_global.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_global;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
