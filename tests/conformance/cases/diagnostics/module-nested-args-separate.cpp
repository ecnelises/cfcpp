/* cf-test
purpose = "Match an expanded class parameter against its prior list deduction."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_separate.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_separate;
int main() {
  return f(List<int, short>{}, Box<int>{}, Box<int>{}); // cf-fail
}
