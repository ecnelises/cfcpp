/* cf-test
purpose = "Form a pointer from an unevaluated dependent member call with the current argument."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_refcall.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_refcall;
template<class... Ts> struct Seq {};
int verify(Seq<int *, short *, char *>) { return 42; }
struct Target {
  template<class Z> Z leaf(Z);
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
