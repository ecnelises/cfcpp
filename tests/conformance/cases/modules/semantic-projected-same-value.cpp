/* cf-test
purpose = "Two uses of a member initialized by a named closure denote the same mapping."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_same_value.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_same_value;
int main() { return X<4>{}.f(); }
