/* cf-test
purpose = "Resolve sizeof in a generic lambda through its own template head."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_size.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_size;
int main() { return X<4>::v(42); }
