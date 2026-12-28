/* cf-test
purpose = "Check each comparison result in an outer parameter pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_grouped.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_grouped;
int main() {
  return f<int, short>(List<int, short>{}, Seq<1>{}, Seq<0>{}); // cf-fail
}
