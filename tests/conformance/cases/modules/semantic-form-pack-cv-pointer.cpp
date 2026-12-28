/* cf-test
purpose = "Preserve the distinction between a qualified pointee and a qualified pointer."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_cv_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_cv_pointer;
template<class... Ts> struct Seq {};
int verify(
    Seq<const volatile int *, const volatile short *, const volatile char *>) {
  return 42;
}
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
