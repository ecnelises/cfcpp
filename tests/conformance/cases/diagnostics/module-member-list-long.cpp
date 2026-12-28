/* cf-test
purpose = "Reject an extra pair past the end of the class pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_list_long.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_list_long;
int main() {
  return Left<int, short>{}.f( // cf-fail
      List<Pair<int, short>, Pair<short, int>, Pair<int, char>>{});
}
