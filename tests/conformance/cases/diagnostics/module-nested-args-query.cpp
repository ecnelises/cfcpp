/* cf-test
purpose = "Compare a nested size argument with the explicit pack length."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_query.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_query;
int main() {
  return f<int, short>(List<Seq<1>, int, short>{}); // cf-fail
}
