/* cf-test
purpose = "Preserve the element type in the address of a function parameter."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_address.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_address;
template<class... Ts> struct Seq {};
int verify(Seq<int *, short *, char *>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
