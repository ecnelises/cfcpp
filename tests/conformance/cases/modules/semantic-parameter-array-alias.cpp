/* cf-test
purpose = "Apply parameter adjustment when a dependent alias yields a multidimensional array."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_array_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_array_alias;
int main() {
  int a[2][2]{{1, 2}, {3, 40}};
  return give(a);
}
