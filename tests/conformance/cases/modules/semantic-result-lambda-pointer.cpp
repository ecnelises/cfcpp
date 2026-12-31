/* cf-test
purpose = "Dereference an imported lambda's pointer placeholder result."
clauses = ["module.import", "dcl.spec.auto", "expr.prim.lambda"]
mode = "run"
result = 42
units = ["units/semantic_result_lambda_pointer.cppm"]
*/
import semantic_result_lambda_pointer;

int main() {
  int v = 42;
  return read(v);
}
