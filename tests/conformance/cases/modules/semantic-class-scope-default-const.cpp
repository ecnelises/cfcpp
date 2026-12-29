/* cf-test
purpose = "Keep const on a member template default naming the current class."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_const.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_const;
int main() { return X<int>::f(); }
