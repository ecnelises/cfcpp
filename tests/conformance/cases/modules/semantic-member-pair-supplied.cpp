/* cf-test
purpose = "Check explicit arguments after instantiating the fixed class prefix of an imported member."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_supplied.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_supplied;
int main() {
  return Left<int, short>{}.f<short, int>(1, short(), Pair<int, short>{},
                                          Pair<short, int>{});
}
