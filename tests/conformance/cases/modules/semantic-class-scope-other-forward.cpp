/* cf-test
purpose = "Reconcile an alias naming another specialization with a renamed class forward declaration."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_forward.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_forward;
int main() { return X<char>{}.f(); }
