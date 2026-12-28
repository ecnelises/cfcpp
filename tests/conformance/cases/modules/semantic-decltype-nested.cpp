/* cf-test
purpose = "Retain an argument reference inside a nested template-id under the enclosing ellipsis."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_nested;
int verify(Seq<Seq<int>, Seq<short>, Seq<char>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
