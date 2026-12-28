/* cf-test
purpose = "Select both packs at the inner template argument expansion."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_inner.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_inner;
int verify(Seq<Seq<int &&, short &&, char &&>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
