/* cf-test
purpose = "Empty expansions preserve the fixed prefix and intervening type."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_fixed;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 39); }
};
int main() {
  Target x;
  return eval(x);
}
