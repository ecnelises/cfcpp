/* cf-test
purpose = "Retain the arity of unnamed class parameters when importing a member template."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_unnamed.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_unnamed;
int main() {
  return Left<int, short>{}.f(1, short(), Pair<int, short>{},
                              Pair<short, int>{});
}
