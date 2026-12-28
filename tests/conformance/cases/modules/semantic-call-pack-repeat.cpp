/* cf-test
purpose = "Preserve both expansion sites and their surrounding fixed arguments."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_repeat.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_repeat;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 21); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'c');
}
