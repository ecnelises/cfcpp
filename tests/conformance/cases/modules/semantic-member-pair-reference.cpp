/* cf-test
purpose = "Form class reference parameters before deducing the imported member pack."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_reference;
int main() {
  return Left<int, short>{}.f(1, short(), Pair<int, short>{},
                              Pair<short, int>{});
}
