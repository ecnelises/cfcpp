/* cf-test
purpose = "Repeat the same pack with independent declarators."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_paired.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_paired;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 11); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'c');
}
