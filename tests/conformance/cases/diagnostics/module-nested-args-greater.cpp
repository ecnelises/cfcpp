/* cf-test
purpose = "Reject an incorrect comparison result inside a sequence."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_greater.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_greater;
int main() {
  return f<int, short>(List<int, short>{}, Seq<1, 0>{}); // cf-fail
}
