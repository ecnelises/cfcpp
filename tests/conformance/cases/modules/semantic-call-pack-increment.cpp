/* cf-test
purpose = "Substitute each integer before evaluating the expanded template argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_increment.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_increment;
struct Target {
  template<int... Ns> int run() { return (Ns + ... + 0); }
};
int main() {
  Target x;
  return eval<17, 23>(x);
}
