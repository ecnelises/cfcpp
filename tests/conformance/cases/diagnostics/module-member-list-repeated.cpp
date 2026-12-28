/* cf-test
purpose = "Reject inconsistent member deductions from pairs and subsequent arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_list_repeated.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_list_repeated;
int main() {
  return Left<int, short>{}.f(List<Pair<int, short>, Pair<short, int>>{}, // cf-fail
                              short(), 'a');
}
