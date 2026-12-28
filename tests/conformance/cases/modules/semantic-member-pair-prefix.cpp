/* cf-test
purpose = "Match a fixed class prefix and a trailing member expansion imported from a semantic class pattern."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_prefix;
int main() {
  return Left<int, short>{}.f(1, short(), Pair<int, short>{},
                              Pair<short, int>{});
}
