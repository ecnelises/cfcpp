/* cf-test
purpose = "Apply integral promotion in an unevaluated operand for each pack element."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_arithmetic.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_arithmetic;
template<class... Ts> struct Seq {};
int verify(Seq<int, int, int>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
