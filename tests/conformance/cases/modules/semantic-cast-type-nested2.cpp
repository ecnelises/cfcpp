/* cf-test
purpose = "Bind consecutive casts to different cv-qualified references."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_type_nested2.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_type_nested2;
template<class... Ts> struct Seq {};
int verify(Seq<const int &, const short &, const char &>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
