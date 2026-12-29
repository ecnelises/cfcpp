/* cf-test
purpose = "A member template sees an alias of the enclosing class template-id."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_body_member_template.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_body_member_template;
int main() { return X<int>{}.f(38); }
