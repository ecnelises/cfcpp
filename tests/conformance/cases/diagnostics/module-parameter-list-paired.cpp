/* cf-test
purpose = "Check both components of a pair against two known packs."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_paired.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_paired;
int main() {
  return X<int, short>{}.f( // cf-fail
      List<int, short>{}, List<Pair<int, int>, Pair<short, char>>{});
}
