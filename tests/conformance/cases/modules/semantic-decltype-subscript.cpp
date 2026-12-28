/* cf-test
purpose = "Use the lvalue category of an unevaluated subscript before reference collapsing."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_subscript.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_subscript;
template<class... Ts> struct Seq {};
int verify(Seq<int &, short &>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, (int *)nullptr, (short *)nullptr);
}
