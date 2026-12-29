/* cf-test
purpose = "Resolve a class type alias through a globally qualified namespace and template-id."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_namespace_global.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_namespace_global;
int main() { return N::X<int>{}.f(); }
