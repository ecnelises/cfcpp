/* cf-test
purpose = "Use sizeof the declared type as a nested constant argument."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_valtype.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_valtype;
template<class... Ts> struct Seq {};
int verify(Seq<Cell<4>, Cell<2>, Cell<1>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
