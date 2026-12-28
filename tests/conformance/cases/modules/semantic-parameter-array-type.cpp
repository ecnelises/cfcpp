/* cf-test
purpose = "Adjust an explicitly supplied array type in a by-value function template parameter."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_array_type.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_array_type;
int main() {
  int a[]{1, 42};
  return give<int[2]>(a);
}
