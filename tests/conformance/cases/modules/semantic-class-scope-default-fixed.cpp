/* cf-test
purpose = "An explicitly fixed specialization remains separate from the class owning the default."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_fixed;
int main() { return X<char>::f(); }
