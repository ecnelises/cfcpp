/* cf-test
purpose = "Instantiating the enclosing class need not call its generic lambda."
clauses = ["module.import", "expr.prim.lambda.closure", "temp.param"]
units = ["units/semantic_projected_unused.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_unused;
int main() { return sizeof(X<4>) + 41; }
