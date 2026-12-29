/* cf-test
purpose = "Keep pointer and cv layers outside a qualified type alias."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_const_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_const_pointer;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
