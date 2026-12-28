/* cf-test
purpose = "Deduce a member pack alongside a bound class pack within a single list of pairs."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_list.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_list;
int main() {
  return Left<int, short>{}.f(List<Pair<int, short>, Pair<short, int>>{});
}
