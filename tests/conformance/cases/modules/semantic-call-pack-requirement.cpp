/* cf-test
purpose = "Substitute an explicit member template pack in a simple requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_requirement;
struct Target {
  template<class... Ts> int run() { return (sizeof(Ts) + ... + 35); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 's');
}
