/* cf-test
purpose = "Expand a type whose only unexpanded pack occurs inside its array bound."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_offset.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_offset;
template<class... Ts> struct Seq {};
int verify(Seq<int[5], int[3], int[2]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
