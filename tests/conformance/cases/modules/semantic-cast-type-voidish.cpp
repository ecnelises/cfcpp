/* cf-test
purpose = "A discarded-value cast has type void inside the pointer type-id."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_voidish.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_voidish;
template<class... Ts> struct Seq {};
int verify(Seq<void *, void *, void *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
