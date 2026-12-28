/* cf-test
purpose = "Drop an empty expansion without evaluating a decltype operand."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_empty;
template<class... Ts> struct Seq {};
int verify(Seq<>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x);
}
