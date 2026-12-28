/* cf-test
purpose = "Keep an explicit return type and a cast of the enclosing argument."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_result.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_result;
int main() { return X<4>::v(38); }
