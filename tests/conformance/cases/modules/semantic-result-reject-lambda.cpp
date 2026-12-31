/* cf-test
purpose = "Keep the lambda's const result through a decltype(auto) wrapper."
clauses = ["module.import", "dcl.spec.auto", "expr.prim.lambda"]
mode = "diagnose"
units = ["units/semantic_result_reject_lambda.cppm"]
code = "E.type.modify"
*/
import semantic_result_reject_lambda;

int main() {
  int n = 40;
  get(n) += 2; // cf-fail
  return n;
}
