/* cf-test
purpose = "Use a decltype operand as the element type of a fixed array."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.array", "temp.variadic"]
units = ["units/semantic_decltype_arr.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_arr;
template<class... Ts> struct Seq {};
int verify(Seq<int[2], short[2], char[2]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
