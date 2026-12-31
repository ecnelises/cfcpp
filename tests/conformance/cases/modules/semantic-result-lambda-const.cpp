/* cf-test
purpose = "Preserve the const reference result of a lambda in an imported template."
clauses = ["module.import", "dcl.spec.auto", "expr.prim.lambda"]
mode = "run"
result = 42
units = ["units/semantic_result_lambda_const.cppm"]
*/
import semantic_result_lambda_const;

int main() {
  int v = 42;
  return read(v);
}
