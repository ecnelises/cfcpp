/* cf-test
purpose = "Empty value packs leave a fixed non-type argument intact."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_zero.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_zero;
struct Target {
  template<int... V> int run() { return (V + ... + 0); }
};
int main() {
  Target x;
  return eval<>(x);
}
