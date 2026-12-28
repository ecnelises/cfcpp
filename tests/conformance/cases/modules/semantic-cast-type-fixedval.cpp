/* cf-test
purpose = "A fixed reference target may bind temporaries created from other types."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_fixedval.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_fixedval;
template<class... Ts> struct Seq {};
int verify(Seq<const int &, const int &, const int &>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
