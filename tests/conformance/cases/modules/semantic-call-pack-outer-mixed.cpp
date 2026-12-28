/* cf-test
purpose = "Combine a single outer fold element with the full inner type list."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_outer_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_outer_mixed;
struct Target {
  template<class... V> int run(int n) { return n + sizeof...(V); }
};
int main() {
  Target x;
  return eval(x, 13, 23);
}
