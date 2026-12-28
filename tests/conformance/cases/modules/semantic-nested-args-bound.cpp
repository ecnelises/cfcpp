/* cf-test
purpose = "Use the number of nested arguments in the next array bound."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_bound;
int main() {
  int a[2] = {13, 29};
  return f(List<int, short>{}, a);
}
