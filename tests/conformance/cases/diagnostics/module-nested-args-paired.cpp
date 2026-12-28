/* cf-test
purpose = "Reject inconsistent deductions within one repeated pair pattern."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_paired.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_paired;
int main() {
  return f(List<Pair<int, int>, Pair<short, int>>{}); // cf-fail
}
