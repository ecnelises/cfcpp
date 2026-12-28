/* cf-test
purpose = "Select the same function argument for the element type and array length."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.array", "temp.variadic"]
units = ["units/semantic_decltype_boundcall.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_boundcall;
template<class... Ts> struct Seq {};
int verify(Seq<int[4], short[2], char[1]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
