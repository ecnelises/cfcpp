/* cf-test
purpose = "A globally qualified static member comes from the indicated fixed specialization."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_static;
int main() { return X<char>{}.f(); }
