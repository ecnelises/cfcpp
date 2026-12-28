/* cf-test
purpose = "An inner explicit type follows the invented parameter of the outer call."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_mixed_heads.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_mixed_heads;
int main() { return X<4>::v(40)(2); }
