/* cf-test
purpose = "Preserve the declared rvalue reference of each named forwarding parameter."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_forwarding.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_forwarding;
template<class... Ts> struct Seq {};
int verify(Seq<int &&, short &&, char &&>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
