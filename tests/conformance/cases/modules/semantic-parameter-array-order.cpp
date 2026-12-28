/* cf-test
purpose = "Retain partial ordering between an adjusted array and a by-value parameter."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_array_order.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_array_order;
int main() {
  int n = 1;
  return give(&n);
}
