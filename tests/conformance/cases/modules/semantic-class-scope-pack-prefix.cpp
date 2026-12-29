/* cf-test
purpose = "The fixed head precedes the expanded pack in a current specialization."
clauses = ["module.import", "temp.local", "temp.variadic"]
units = ["units/semantic_class_scope_pack_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pack_prefix;
int main() { return X<int, char>{}.f(); }
