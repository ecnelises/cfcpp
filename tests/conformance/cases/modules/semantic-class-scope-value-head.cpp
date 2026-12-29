/* cf-test
purpose = "A constant argument can identify the current class specialization."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_value_head.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_value_head;
int main() { return X<42>{}.f(); }
