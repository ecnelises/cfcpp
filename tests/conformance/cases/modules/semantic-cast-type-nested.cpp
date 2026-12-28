/* cf-test
purpose = "Form a class specialization on a cast expression before expanding the argument."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_nested;
int verify(Seq<Seq<int &&>, Seq<short &&>, Seq<char &&>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
