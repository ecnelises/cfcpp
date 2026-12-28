/* cf-test
purpose = "Expand the full inner list again for every outer function parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_doubled.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_doubled;
int main() {
  return f<int, short>(List<List<int, short>, int>{},
                       List<List<int, short>, short>{});
}
