/* cf-test
purpose = "Match explicitly supplied member types at corresponding positions in a list."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_list_explicit.cppm"]
mode = "run"
result = 42
*/
import semantic_member_list_explicit;
int main() {
  return Left<int, short>{}.f<short, int>(
      List<Pair<int, short>, Pair<short, int>>{});
}
