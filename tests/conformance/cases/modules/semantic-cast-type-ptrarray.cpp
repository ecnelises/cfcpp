/* cf-test
purpose = "Retain the grouping in a pointer-to-array cast target."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_ptrarray.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_ptrarray;
template<class... Ts> struct Seq {};
int verify(Seq<int (*)[2], short (*)[2], char (*)[2]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
