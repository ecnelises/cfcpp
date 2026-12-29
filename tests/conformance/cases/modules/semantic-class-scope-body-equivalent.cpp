/* cf-test
purpose = "An equivalent argument alias in the qualifier still names the enclosing specialization."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_body_equivalent.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_body_equivalent;
int main() { return X<int>{}.f(38); }
