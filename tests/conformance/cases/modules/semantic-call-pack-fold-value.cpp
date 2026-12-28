/* cf-test
purpose = "The inner fold uses all values while the outer pattern uses a single element."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_fold_value.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_fold_value;
struct Target {
  template<int... V> int run() { return (V + ... + 0); }
};
int main() {
  Target x;
  return eval<8, 6>(x);
}
