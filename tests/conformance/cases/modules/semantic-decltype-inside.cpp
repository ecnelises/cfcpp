/* cf-test
purpose = "Select each function argument for an expansion inside a template-id."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_inside.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_inside;
int verify(Seq<Seq<int, short, char>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
