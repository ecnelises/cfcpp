/* cf-test
purpose = "Enforce the unnamed fixed parameters of an imported member template."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_pair_unnamed.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_pair_unnamed;
int main() {
  return Left<int, short>{}.f(nullptr, short(), Pair<int, short>{}, // cf-fail
                              Pair<short, int>{});
}
