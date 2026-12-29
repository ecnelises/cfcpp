/* cf-test
purpose = "Follow an alias of the injected class when mapping a second member alias."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_inner.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_inner;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
