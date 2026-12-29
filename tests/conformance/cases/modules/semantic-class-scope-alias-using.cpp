/* cf-test
purpose = "Restore an alias declared through an earlier alias of the injected class."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_alias_using.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_using;
int main() { return X<int>{42}.f(); }
