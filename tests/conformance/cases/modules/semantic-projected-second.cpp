/* cf-test
purpose = "Select the second of two explicit parameters as the result type."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_second.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_second;
int main() { return X<4>::v(40, 2); }
