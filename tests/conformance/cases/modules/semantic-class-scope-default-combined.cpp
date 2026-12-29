/* cf-test
purpose = "A later value default can combine a qualified static member with the defaulted injected type."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_combined.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_combined;
int main() { return X<int>::f(); }
