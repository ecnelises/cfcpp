/* cf-test
purpose = "Resolve typename and a template-id before comparing an alias with its parameter."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_template_id.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_template_id;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
