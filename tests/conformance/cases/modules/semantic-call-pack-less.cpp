/* cf-test
purpose = "Keep a parenthesized comparison inside an expanded value argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_less.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_less;
struct Target {
  template<int... Ns> int run() { return (Ns + ... + 40); }
};
int main() {
  Target x;
  return eval<2, 3, 19>(x);
}
