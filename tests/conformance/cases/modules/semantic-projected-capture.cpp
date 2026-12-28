/* cf-test
purpose = "An init-capture uses the enclosing parameter before entering the call operator."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_capture.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_capture;
int main() { return X<4>::v(38); }
