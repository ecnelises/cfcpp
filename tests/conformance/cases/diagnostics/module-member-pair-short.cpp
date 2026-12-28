/* cf-test
purpose = "Reject different expansion lengths in an imported member signature."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_pair_short.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_pair_short;
int main() {
  return Left<int, short>{}.f(Pair<int, short>{}); // cf-fail
}
