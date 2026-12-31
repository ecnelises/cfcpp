/* cf-test
purpose = "Call a local closure twice and keep the reference to the source object."
clauses = ["module.import", "dcl.spec.auto", "expr.prim.lambda"]
mode = "run"
result = 42
units = ["units/semantic_result_lambda_local.cppm"]
*/
import semantic_result_lambda_local;

int main() {
  int n = 40;
  bump(n);
  return n;
}
