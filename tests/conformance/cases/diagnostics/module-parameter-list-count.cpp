/* cf-test
purpose = "Retain the class pack length at each member argument position."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_count.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_count;
int main() {
  return X<1, 2>{}.check(Cell<2, int>{13}, Cell<1, short>{29}); // cf-fail
}
