/* cf-test
purpose = "Reject an empty imported expansion when two elements are required."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_pair_missing.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_pair_missing;
int main() {
  return Left<int, short>{}.f(); // cf-fail
}
