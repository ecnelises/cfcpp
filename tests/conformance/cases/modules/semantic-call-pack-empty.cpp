/* cf-test
purpose = "An empty expansion still selects a member template over an ordinary overload."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_empty;
struct Target {
  int run() { return 1; }
  template<class... U> int run() { return (sizeof(U) + ... + 42); }
};
int main() {
  Target x;
  return eval(x);
}
