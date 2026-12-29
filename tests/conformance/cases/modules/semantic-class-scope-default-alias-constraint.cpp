/* cf-test
purpose = "Bind an alias-qualified bool default before checking the member requirement."
clauses = ["module.import", "temp.param", "temp.constr.decl"]
units = ["units/semantic_class_scope_default_alias_constraint.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_alias_constraint;
int main() { return X<int>::f(); }
