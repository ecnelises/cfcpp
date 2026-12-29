/* cf-test
purpose = "An alias of the injected class is equivalent to its current specialization in a constraint."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_alias;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
