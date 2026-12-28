/* cf-test
purpose = "Deduce through a reference to an array of list objects."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_arr.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_arr;
int main() {
  List<int, short> a[2];
  return f(a);
}
