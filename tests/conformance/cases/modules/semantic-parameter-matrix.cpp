/* cf-test
purpose = "Keep inner bounds and parameter names when adjusting array parameters."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_matrix.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_matrix;
int main() {
  int a[1][2]{{1, 40}};
  return give(a);
}
