/* cf-test
purpose = "Reject a list shorter than the bound class pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_list_short.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_list_short;
int main() {
  return Left<int, short>{}.f(List<Pair<int, short>>{}); // cf-fail
}
