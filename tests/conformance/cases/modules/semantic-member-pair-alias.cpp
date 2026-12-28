/* cf-test
purpose = "Match a class element through an imported alias expansion."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_alias;
int main() {
  return Left<int, short>{}.f(Pair<int, short>{}, Pair<short, int>{});
}
