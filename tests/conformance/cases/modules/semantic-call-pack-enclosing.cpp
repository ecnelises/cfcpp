/* cf-test
purpose = "Expand a class parameter pack inside a member template."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_enclosing.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_enclosing;
struct Target {
  template<class... Ts> int run() { return (sizeof(Ts) + ... + 35); }
};
int main() {
  Target x;
  return M<int, short, char>{}.call(x);
}
