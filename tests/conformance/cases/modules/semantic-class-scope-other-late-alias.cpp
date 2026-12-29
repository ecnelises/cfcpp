/* cf-test
purpose = "A member body can use a later alias of the current specialization."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_late_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_late_alias;
int main() { return X<char>{}.f(); }
