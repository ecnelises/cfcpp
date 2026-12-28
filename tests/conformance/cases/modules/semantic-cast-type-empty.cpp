/* cf-test
purpose = "Remove an empty cast expansion without binding a nonexistent argument."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_empty;
template<class... Ts> struct Seq {};
int verify(Seq<>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x);
}
