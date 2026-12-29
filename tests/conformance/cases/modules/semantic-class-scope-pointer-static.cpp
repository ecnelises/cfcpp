/* cf-test
purpose = "A static member can hold a null pointer to the enclosing class specialization."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_pointer_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pointer_static;
int main() { return X<int>{}.f(); }
