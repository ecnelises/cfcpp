/* cf-test
purpose = "Bind the current function parameter in an imported array bound."
clauses = ["module.import", "expr.sizeof", "temp.arg.explicit", "dcl.array", "temp.variadic"]
units = ["units/semantic_decltype_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_bound;
template<class... Ts> struct Seq {};
int verify(Seq<int[4], int[2], int[1]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
