/* cf-test
purpose = "The type of an abbreviated parameter stays visible to decltype."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_invented.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_invented;
int main() { return X<4>::v(42); }
