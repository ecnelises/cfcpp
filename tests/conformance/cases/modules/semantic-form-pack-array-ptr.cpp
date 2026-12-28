/* cf-test
purpose = "Distinguish pointers to arrays from arrays of pointers in an expansion."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_array_ptr.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_array_ptr;
template<class... Ts> struct Seq {};
int verify(Seq<int (*)[2], short (*)[2], char (*)[2]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
