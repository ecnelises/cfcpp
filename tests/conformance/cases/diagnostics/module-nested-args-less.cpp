/* cf-test
purpose = "Check the value of a grouped less-than expression after expansion."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_less.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_less;
int main() {
  return f<int, short>(List<int, short>{}, Seq<1, 1>{}); // cf-fail
}
