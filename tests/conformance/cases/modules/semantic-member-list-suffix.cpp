/* cf-test
purpose = "Expand a fully bound list of pairs ahead of a fixed suffix."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_list_suffix.cppm"]
mode = "run"
result = 42
*/
import semantic_member_list_suffix;
int main() {
  return Left<int, short>{}.f<short, int>(
      List<Pair<int, short>, Pair<short, int>, int>{});
}
