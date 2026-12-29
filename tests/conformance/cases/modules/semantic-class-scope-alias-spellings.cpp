/* cf-test
purpose = "The short class name and its template-id select the same member alias."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_spellings.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_spellings;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
