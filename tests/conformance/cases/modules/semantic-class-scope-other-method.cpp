/* cf-test
purpose = "Use a member template parameter to instantiate another class specialization."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_method.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_method;
int main() { return X<char>{}.f(38); }
