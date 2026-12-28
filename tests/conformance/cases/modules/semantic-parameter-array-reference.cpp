/* cf-test
purpose = "Preserve the extent when the parameter refers to an array."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_array_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_array_reference;
int main() {
  int a[]{0, 40};
  return give(a);
}
