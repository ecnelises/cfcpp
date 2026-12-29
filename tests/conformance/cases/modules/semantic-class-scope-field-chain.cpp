/* cf-test
purpose = "A chain of aliases to the current class can supply a field type and value."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_field_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_field_chain;
int main() { return X<int>{}.f(); }
