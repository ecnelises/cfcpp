/* cf-test
purpose = "Evaluate the complete object size through an alias of the injected class."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_alias_size.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_size;
int main() { return X<int>{}.f(); }
