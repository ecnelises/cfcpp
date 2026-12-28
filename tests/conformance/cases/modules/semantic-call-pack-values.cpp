/* cf-test
purpose = "Expand the outer integer arguments in a member template-id."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_values.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_values;
struct Target {
  template<int... Ns> int run() { return (Ns + ... + 0); }
};
int main() {
  Target x;
  return eval<12, 30>(x);
}
