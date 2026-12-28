/* cf-test
purpose = "Preserve a pack use in a lambda body inside an imported function."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_lambda.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_lambda;
struct Target {
  template<class... Ts> int run() { return (sizeof(Ts) + ... + 35); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 's');
}
