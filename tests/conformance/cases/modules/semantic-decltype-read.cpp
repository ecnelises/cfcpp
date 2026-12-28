/* cf-test
purpose = "Apply integral promotion inside decltype before forming a pointer."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_read.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_read;
template<class... Ts> struct Seq {};
int verify(Seq<int *, int *, int *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
