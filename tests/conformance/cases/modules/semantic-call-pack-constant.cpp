/* cf-test
purpose = "Evaluate a member template pack expansion at compile time and at runtime."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_constant.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_constant;
struct Target {
  template<class... Ts> constexpr int run() { return (sizeof(Ts) + ... + 35); }
};
int main() {
  Target x;
  static_assert(eval(Target{}, 1, short(), 'a') == 42);
  return eval(x, 1, short(), 'a');
}
