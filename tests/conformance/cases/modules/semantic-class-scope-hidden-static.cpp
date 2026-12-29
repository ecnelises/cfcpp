/* cf-test
purpose = "A parameter hides an unqualified static name without changing its qualified lookup."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_hidden_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_hidden_static;
int main() { return X<int>{}.f(0); }
