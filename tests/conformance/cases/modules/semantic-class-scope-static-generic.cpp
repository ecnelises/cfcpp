/* cf-test
purpose = "Qualified lookup preserves a member initialized through a two-parameter generic lambda."
clauses = ["module.import", "temp.constr.atomic", "expr.prim.lambda.closure"]
units = ["units/semantic_class_scope_static_generic.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_static_generic;
int main() { return X<4>{}.f(); }
