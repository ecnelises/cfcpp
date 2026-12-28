/* cf-test
purpose = "Preserve volatile qualification of each explicit template argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_volatile.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_volatile;
template<class... Ts> struct Seq {};
int verify(Seq<volatile int, volatile short, volatile char>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
