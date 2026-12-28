/* cf-test
purpose = "Use the type of an unevaluated size query for each argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_size.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_size;
template<class... Ts> struct Seq {};
int verify(
    Seq<decltype(sizeof(int)), decltype(sizeof(int)), decltype(sizeof(int))>) {
  return 42;
}
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
