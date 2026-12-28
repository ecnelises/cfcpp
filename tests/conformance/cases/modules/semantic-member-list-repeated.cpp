/* cf-test
purpose = "Agree on member types from both a list of pairs and a function parameter pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_list_repeated.cppm"]
mode = "run"
result = 42
*/
import semantic_member_list_repeated;
int main() {
  return Left<int, short>{}.f(List<Pair<int, short>, Pair<short, int>>{},
                              short(), 2);
}
