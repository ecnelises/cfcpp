/* cf-test
purpose = "Restore a pointer to the current class as a member type default."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_pointer;
int main() { return X<int>::f(); }
