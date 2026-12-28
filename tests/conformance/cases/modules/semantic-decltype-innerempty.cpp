/* cf-test
purpose = "Keep the nested template-id when its entire argument list expands to nothing."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_innerempty.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_innerempty;
int verify(Seq<Seq<>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x);
}
