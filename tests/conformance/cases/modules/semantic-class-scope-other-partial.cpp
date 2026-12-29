/* cf-test
purpose = "A dependent pointer argument can select a partial specialization declared before use."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_partial.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_partial;
int main() { return X<char>{}.f(); }
