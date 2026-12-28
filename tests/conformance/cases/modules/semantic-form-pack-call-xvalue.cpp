/* cf-test
purpose = "Preserve the xvalue result of each unevaluated member template call."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_call_xvalue.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_call_xvalue;
template<class... Ts> struct Seq {};
int verify(Seq<int &&, short &&, char &&>) { return 42; }
struct Target {
  template<class T> T &&move();
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
