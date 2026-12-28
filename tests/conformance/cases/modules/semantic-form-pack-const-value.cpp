/* cf-test
purpose = "Retain the written top-level const of a by-value parameter in decltype."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_const_value.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_const_value;
template<class... Ts> struct Seq {};
int verify(Seq<const int, const short, const char>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
