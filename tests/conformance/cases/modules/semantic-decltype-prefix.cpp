/* cf-test
purpose = "Place a fixed argument before the expanded pointer types."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_prefix;
template<class... Ts> struct Seq {};
int verify(Seq<int, int *, short *, char *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
