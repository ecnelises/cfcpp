/* cf-test
purpose = "Preserve declared types and lvalue categories alongside the corresponding type pack."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_together.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_together;
int verify(Seq<Seq<int, int, int &>, Seq<short, short, short &>,
               Seq<char, char, char &>>) {
  return 42;
}
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
