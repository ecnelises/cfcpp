/* cf-test
purpose = "A constant initializer can read an earlier static member through the injected class name."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_static_initializer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_static_initializer;
int main() { return X<int>{}.f(); }
