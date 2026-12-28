/* cf-test
purpose = "Bind the element pack again in the bound of each expanded array type."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_bound;
template<class... Ts> struct Seq {};
int verify(Seq<int[4], short[2], char[1]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
