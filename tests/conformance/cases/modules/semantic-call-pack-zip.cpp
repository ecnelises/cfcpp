/* cf-test
purpose = "Expand enclosing class and member template packs in lockstep."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_zip.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_zip;
struct Target {
  template<int... Ns> int run() { return (Ns + ... + 30); }
};
int main() {
  Target x;
  return A<int, short>{}.eval(x, short(), 2);
}
