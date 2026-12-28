/* cf-test
purpose = "Qualify only the inner pointer when expanding a multilevel declarator."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_indirect.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_indirect;
template<class... Ts> struct Seq {};
int verify(Seq<int *const *, short *const *, char *const *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
