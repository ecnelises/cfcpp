/* cf-test
purpose = "Preserve a fixed suffix after a supplied pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_left.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_left;
int main() {
  return f<int, short>(List<int, short, char>{}); // cf-fail
}
