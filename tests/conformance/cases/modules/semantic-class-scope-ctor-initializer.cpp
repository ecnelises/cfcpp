/* cf-test
purpose = "A mem-initializer reads the static member selected by the injected name."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_ctor_initializer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_ctor_initializer;
int main() { return X<int>{}.i; }
