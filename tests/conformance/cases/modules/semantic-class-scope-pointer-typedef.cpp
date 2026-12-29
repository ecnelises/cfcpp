/* cf-test
purpose = "A typedef for the current specialization can be used to declare a pointer field."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_pointer_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pointer_typedef;
int main() { return X<int>{}.f(); }
