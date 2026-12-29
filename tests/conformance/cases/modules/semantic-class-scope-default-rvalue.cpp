/* cf-test
purpose = "A default type may be an rvalue reference to the enclosing class."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_rvalue.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_rvalue;
int main() { return X<int>::f(); }
