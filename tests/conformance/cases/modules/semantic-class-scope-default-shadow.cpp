/* cf-test
purpose = "A function parameter cannot hide a member qualified in an earlier default."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_shadow.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_shadow;
int main() { return X<int>::f(0); }
