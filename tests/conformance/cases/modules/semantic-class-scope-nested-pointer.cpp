/* cf-test
purpose = "An injected name in a nested class refers to the nested class."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_nested_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_nested_pointer;
int main() { return X<int>::Y{}.f(); }
