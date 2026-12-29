/* cf-test
purpose = "Preserve every qualifier in a chain rooted at the enclosing template-id."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_body_alias_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_body_alias_chain;
int main() { return X<int>{}.f(38); }
