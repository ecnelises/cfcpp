/* cf-test
purpose = "Use the namespace of the primary to find the static data member."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_namespace_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_namespace_static;
int main() { return N::X<int>{}.f(); }
