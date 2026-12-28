/* cf-test
purpose = "Use the declared type of the current function parameter in an rvalue cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_decl.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_decl;
template<class... Ts> struct Seq {};
int verify(Seq<int &&, short &&, char &&>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
