/* cf-test
purpose = "Add an rvalue reference layer after computing each argument type."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.ref", "temp.variadic"]
units = ["units/semantic_decltype_rref.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_rref;
template<class... Ts> struct Seq {};
int verify(Seq<int &&, short &&, char &&>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
