/* cf-test
purpose = "Combine an unexpanded size query with aligned type and function pack elements."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_size_count.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_size_count;
struct Target {
  template<int... V> int run() { return (V + ... + 0) - 13; }
};
int main() {
  Target x;
  return eval(x, 1, 2, 3, short(), 'a');
}
