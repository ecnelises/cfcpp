/* cf-test
purpose = "Allow standard conversions to the imported class prefix before matching pairs."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_conversion;
int main() {
  return Left<int, short>{}.f(char(), 2, Pair<int, short>{},
                              Pair<short, int>{});
}
