/* cf-test
purpose = "Adjust an unnamed array parameter while retaining the element qualification."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_array_unnamed.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_array_unnamed;
int main() {
  int x = 1;
  return give(&x);
}
