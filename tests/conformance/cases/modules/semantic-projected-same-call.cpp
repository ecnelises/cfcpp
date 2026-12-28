/* cf-test
purpose = "An immediate call in the initializer preserves the identity of the declared member."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_same_call.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_same_call;
int main() { return X<4>{}.f(); }
