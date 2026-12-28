/* cf-test
purpose = "An initializer can call the freshly formed generic lambda."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_immediate.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_immediate;
int main() { return X<4>::v; }
