/* cf-test
purpose = "A class template can store a pointer to its injected class type."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_pointer_field.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pointer_field;
int main() { return X<int>{}.f(); }
