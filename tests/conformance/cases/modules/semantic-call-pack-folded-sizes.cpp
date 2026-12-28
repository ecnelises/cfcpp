/* cf-test
purpose = "An inner expansion of sizes is independent of the folded function argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_folded_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_folded_sizes;
struct Target {
  template<int... N> int run(int n) { return n + (N + ... + 0); }
};
int main() {
  Target x;
  return eval(x, 12, 14);
}
