/* cf-test
purpose = "A defaulted true class constant makes the constrained member viable."
clauses = ["module.import", "temp.param", "temp.constr.decl"]
units = ["units/semantic_class_scope_default_constraint.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_constraint;
int main() { return X<int>::f(); }
