/* cf-test
purpose = "Substitute an alias template naming a reference as the target of a cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_alias;
template<class... Ts> struct Seq {};
int verify(Seq<int &&, short &&, char &&>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
