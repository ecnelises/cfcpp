/* cf-test
purpose = "Check the complete inner list at every outer expansion position."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_doubled.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_doubled;
int main() {
  return f<int, short>(List<List<int, short>, int>{}, // cf-fail
                       List<List<short, int>, short>{});
}
