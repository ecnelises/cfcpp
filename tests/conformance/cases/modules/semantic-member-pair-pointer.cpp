/* cf-test
purpose = "Substitute each class pointee while deducing an imported member template."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_pointer;
int main() {
  return Left<int, short>{}.f(Pair<const int *, short>{},
                              Pair<const short *, int>{});
}
