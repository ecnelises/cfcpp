/* cf-test
purpose = "Evaluate constant template arguments within a nested function pack expansion."
clauses = ["module.import", "expr.sizeof", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_innerval.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_innerval;
int verify(Seq<Seq<Cell<4>, Cell<2>, Cell<1>>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
