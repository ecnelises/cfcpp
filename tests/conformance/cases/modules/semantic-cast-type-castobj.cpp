/* cf-test
purpose = "An unevaluated cast target can be the only occurrence of a pack."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_castobj.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_castobj;
template<class... Ts> struct Seq {};
int verify(Seq<int, short, char>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
