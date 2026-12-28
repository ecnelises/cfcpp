/* cf-test
purpose = "Reject the second argument when it disagrees with an imported class constant."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_bad_pair_value.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_member_bad_pair_value;
int main() {
  return X<1, 2>{}.check(Cell<1, int>{13}, Cell<3, short>{29}); // cf-fail
}
