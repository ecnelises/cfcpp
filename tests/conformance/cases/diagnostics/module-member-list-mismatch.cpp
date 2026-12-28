/* cf-test
purpose = "Match the class element in each pair even when deducing its other element."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_list_mismatch.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_list_mismatch;
int main() {
  return Left<int, short>{}.f( // cf-fail
      List<Pair<long, short>, Pair<short, int>>{});
}
