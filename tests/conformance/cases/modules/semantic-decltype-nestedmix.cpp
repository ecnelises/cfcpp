/* cf-test
purpose = "Bind a function argument and a template type to the same expansion index."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_nestedmix.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_nestedmix;
int verify(Seq<Seq<int *, int>, Seq<short *, short>, Seq<char *, char>>) {
  return 42;
}
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
