/* cf-test
purpose = "Check a joint expansion against independently deduced member arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_paired.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_paired;
int main() {
  return X<int, short>{}.f(List<int, short>{},
                           List<Pair<int, int>, Pair<short, short>>{});
}
