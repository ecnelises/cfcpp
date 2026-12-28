/* cf-test
purpose = "Apply dependent bounds in declarator order for every element."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_matrix.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_matrix;
template<class... Ts> struct Seq {};
int verify(Seq<int[2][4], short[2][2], char[2][1]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
