/* cf-test
purpose = "Preserve the complete pack size while forming one array per argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_count.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_count;
template<class... Ts> struct Seq {};
int verify(Seq<int[3], short[3], char[3]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
