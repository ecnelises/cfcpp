/* cf-test
purpose = "Expand a function pack and a type pack at distinct sites in one template-id."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_innermix.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_innermix;
int verify(Seq<Seq<int *, short *, char *, int, short, char>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
