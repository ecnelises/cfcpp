/* cf-test
purpose = "An explicit fixed argument selects another specialization even while the primary is being read."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_fixed;
int main() { return X<char>{}.f(); }
