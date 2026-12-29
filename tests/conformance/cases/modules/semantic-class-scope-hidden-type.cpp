/* cf-test
purpose = "The injected class qualifier selects a member type hidden by a parameter."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_hidden_type.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_hidden_type;
int main() { return X<int>{}.f(38); }
