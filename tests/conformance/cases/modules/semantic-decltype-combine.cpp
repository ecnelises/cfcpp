/* cf-test
purpose = "Select an outer argument without changing the width of the inner expansion."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_combine.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_combine;
int verify(Seq<Seq<int, Seq<int, short>>, Seq<short, Seq<int, short>>>) {
  return 42;
}
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short());
}
