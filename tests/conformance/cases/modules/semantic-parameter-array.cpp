/* cf-test
purpose = "Adjust a named array parameter to a pointer after substituting its element type."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_array.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_array;
int main() {
  int a[] = {1, 42};
  return give(a);
}
