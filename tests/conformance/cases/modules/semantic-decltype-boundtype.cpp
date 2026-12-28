/* cf-test
purpose = "Use the declared argument type in an array bound expression."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.array", "temp.variadic"]
units = ["units/semantic_decltype_boundtype.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_boundtype;
template<class... Ts> struct Seq {};
int verify(Seq<int[4], int[2], int[1]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
