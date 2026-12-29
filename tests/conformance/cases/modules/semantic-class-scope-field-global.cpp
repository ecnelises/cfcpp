/* cf-test
purpose = "A global template-id qualifies both a field type and its default initializer."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_field_global.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_field_global;
int main() { return X<int>{}.f(); }
