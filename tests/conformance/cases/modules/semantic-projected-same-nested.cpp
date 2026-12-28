/* cf-test
purpose = "Preserve identity through a generic lambda that returns another closure."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_same_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_same_nested;
int main() { return X<4>{}.f(); }
