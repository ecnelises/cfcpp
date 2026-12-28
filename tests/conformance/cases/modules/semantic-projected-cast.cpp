/* cf-test
purpose = "Reconstruct a conversion using the call operator type parameter."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_cast.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_cast;
int main() { return X<4>::v(42); }
