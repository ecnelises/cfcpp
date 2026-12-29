/* cf-test
purpose = "An array of pointers to the current class does not recursively contain the class."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_pointer_array.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pointer_array;
int main() { return X<int>{}.f(); }
