/* cf-test
purpose = "An argument alias denoting the corresponding parameter still names the current specialization."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_equivalent.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_equivalent;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
