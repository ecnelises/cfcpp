/* cf-test
purpose = "A fixed declared type still has a known size after a generic lambda call."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_fixed_size.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_fixed_size;
int main() { return X<4>{}.f(); }
