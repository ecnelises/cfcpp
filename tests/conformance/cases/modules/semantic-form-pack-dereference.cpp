/* cf-test
purpose = "Form an lvalue reference from dereferencing each parameter address."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_dereference.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_dereference;
template<class... Ts> struct Seq {};
int verify(Seq<int &, short &, char &>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
