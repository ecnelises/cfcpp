/* cf-test
purpose = "Collapse the generic lambda's auto rvalue reference result on a named lvalue."
clauses = ["module.import", "dcl.spec.auto", "expr.prim.lambda"]
mode = "run"
result = 42
units = ["units/semantic_result_lambda_generic.cppm"]
*/
import semantic_result_lambda_generic;

int main() {
  int n = 40;
  update(n);
  return n;
}
