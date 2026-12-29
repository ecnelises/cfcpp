/* cf-test
purpose = "Re-evaluate an unqualified static member default for each class argument."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_integer.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_integer;
int main() { return X<char>::f() + X<int>::f() - 39; }
