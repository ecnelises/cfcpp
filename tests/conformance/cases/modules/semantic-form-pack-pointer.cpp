/* cf-test
purpose = "Build both pointer layers for each deduced element type."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_pointer;
template<class... Ts> struct Seq {};
int verify(Seq<int **, short **, char **>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
