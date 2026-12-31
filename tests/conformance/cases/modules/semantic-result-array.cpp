/* cf-test
purpose = "Bind a deduced reference to the complete array without array-to-pointer conversion."
clauses = ["module.import", "dcl.spec.auto", "dcl.array"]
mode = "run"
result = 42
units = ["units/semantic_result_array.cppm"]
*/
import semantic_result_array;

int main() {
  int a[2] = {2, 40};
  auto &v = array_ref(a);
  static_assert(sizeof(v) == sizeof(a));
  return v[0] + v[1];
}
