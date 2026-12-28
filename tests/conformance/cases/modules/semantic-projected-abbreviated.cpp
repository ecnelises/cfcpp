/* cf-test
purpose = "Preserve both invented call parameters in a member initializer."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_abbreviated.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_abbreviated;
int main() { return X<4>::v(40, 2); }
