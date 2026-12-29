/* cf-test
purpose = "An explicit argument can override an alias-qualified static member default."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_override.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_override;
int main() { return X<char>::f<2>() + X<short>::f(); }
