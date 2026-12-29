/* cf-test
purpose = "A typedef in a class definition can name an alias through the current template-id."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_alias_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_typedef;
int main() { return X<int>{42}.f(); }
