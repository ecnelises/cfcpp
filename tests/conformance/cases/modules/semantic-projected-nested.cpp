/* cf-test
purpose = "An inner generic lambda has a separate head and captures the outer argument."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_nested;
int main() { return X<4>::v(40)(2); }
