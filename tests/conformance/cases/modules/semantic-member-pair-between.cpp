/* cf-test
purpose = "Preserve an ordinary parameter between two imported expansions."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_between.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_between;
int main() {
  return Left<int, short>{}.f(1, short(), 17, Pair<int, short>{},
                              Pair<short, int>{});
}
