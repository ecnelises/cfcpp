/* cf-test
purpose = "Deduce the independent trailing pack of an imported member."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_separate.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_separate;
int main() {
  return Left<int, short>{}.f(1, short(), Pair<int, short>{},
                              Pair<short, int>{});
}
