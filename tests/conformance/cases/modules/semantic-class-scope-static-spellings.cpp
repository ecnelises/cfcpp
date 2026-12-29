/* cf-test
purpose = "A template-id and an unqualified name select the same static data member."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_static_spellings.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_static_spellings;
int main() {
  using R = X<4, 4>;
  return R{}.f();
}
