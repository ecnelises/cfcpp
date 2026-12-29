/* cf-test
purpose = "A template template argument can identify the current instantiation."
clauses = ["module.import", "temp.local", "temp.param"]
units = ["units/semantic_class_scope_template_head.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_template_head;
int main() { return X<S>{}.f(); }
