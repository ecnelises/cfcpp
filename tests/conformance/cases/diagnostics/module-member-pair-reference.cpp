/* cf-test
purpose = "Reject a call missing an argument of an imported reference pack."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_pair_reference.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_pair_reference;
int main() {
  return Left<int, short>{}.f(1, Pair<int, short>{}, // cf-fail
                              Pair<short, int>{});
}
