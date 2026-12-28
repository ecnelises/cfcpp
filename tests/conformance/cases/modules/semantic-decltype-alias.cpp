/* cf-test
purpose = "Substitute decltype of a function argument inside an alias application."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_alias;
template<class... Ts> struct Seq {};
int verify(Seq<int *, short *, char *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
