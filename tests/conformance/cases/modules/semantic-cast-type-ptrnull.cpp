/* cf-test
purpose = "Substitute a pointer to a dependent class specialization in a cast target."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_ptrnull.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_ptrnull;
template<class... Ts> struct Seq {};
int verify(Seq<Box<int> *, Box<short> *, Box<char> *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
