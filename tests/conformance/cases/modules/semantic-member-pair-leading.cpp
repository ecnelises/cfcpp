/* cf-test
purpose = "Keep a fixed leading parameter before the class and member expansions in the imported signature."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_leading.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_leading;
int main() {
  return Left<int, short>{}.f(0, 1, short(), Pair<int, short>{},
                              Pair<short, int>{});
}
