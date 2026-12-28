/* cf-test
purpose = "Reject a non-sequence inside a list of expanded integer sequences."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_valgroup.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_valgroup;
int main() {
  return f(List<Seq<13>, int>{}); // cf-fail
}
