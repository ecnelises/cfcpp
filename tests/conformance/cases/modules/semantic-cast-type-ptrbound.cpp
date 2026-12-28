/* cf-test
purpose = "Retain the current function parameter in the bound of the target type."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_ptrbound.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_ptrbound;
template<class... Ts> struct Seq {};
int verify(Seq<int (*)[4], int (*)[2], int (*)[1]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
