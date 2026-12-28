/* cf-test
purpose = "Preserve a dependent exception specification on an imported closure."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_exception.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_exception;
int main() { return X<4>::v(42); }
