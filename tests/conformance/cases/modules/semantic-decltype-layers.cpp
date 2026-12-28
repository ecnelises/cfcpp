/* cf-test
purpose = "Keep pointer qualifiers separate from the qualifiers of the decltype operand."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_layers.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_layers;
template<class... Ts> struct Seq {};
int verify(Seq<const int *const *, const short *const *, const char *const *>) {
  return 42;
}
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
