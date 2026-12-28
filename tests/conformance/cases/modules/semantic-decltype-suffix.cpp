/* cf-test
purpose = "Keep a fixed suffix after expanding the argument types."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_suffix.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_suffix;
template<class... Ts> struct Seq {};
int verify(Seq<int *, short *, char *, int>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
