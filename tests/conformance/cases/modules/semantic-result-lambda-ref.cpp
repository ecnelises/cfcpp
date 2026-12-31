/* cf-test
purpose = "Modify the caller through a lambda with an auto reference result."
clauses = ["module.import", "dcl.spec.auto", "expr.prim.lambda"]
mode = "run"
result = 42
units = ["units/semantic_result_lambda_ref.cppm"]
*/
import semantic_result_lambda_ref;

int main() {
  int v = 40;
  return bump(v);
}
