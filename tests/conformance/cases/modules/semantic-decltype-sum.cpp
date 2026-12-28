/* cf-test
purpose = "Form pointer types after the arithmetic conversions inside decltype."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_sum.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_sum;
template<class... Ts> struct Seq {};
int verify(Seq<int *, int *, int *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
