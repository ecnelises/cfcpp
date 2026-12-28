/* cf-test
purpose = "Expand explicit template arguments and function arguments at separate sites."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_forward.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_forward;
struct Target {
  template<class... V> int run(V... u) { return (u + ... + 0); }
};
int main() {
  Target x;
  return eval(x, 17, short(20), 5);
}
