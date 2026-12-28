/* cf-test
purpose = "Add a pointer layer after determining the result type of a cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_outer.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_outer;
template<class... Ts> struct Seq {};
int verify(Seq<int *, short *, char *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
