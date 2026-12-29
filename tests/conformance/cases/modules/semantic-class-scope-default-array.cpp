/* cf-test
purpose = "A qualified constant can bound the array type of a member template default."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_array.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_array;
int main() { return X<int>::f(); }
