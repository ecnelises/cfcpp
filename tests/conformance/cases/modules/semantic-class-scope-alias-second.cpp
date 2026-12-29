/* cf-test
purpose = "Recover the second parameter of a qualified alias even when both arguments are int."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_second.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_second;
int main() {
  using Y = X<int, int>;
  return Y{}.f();
}
