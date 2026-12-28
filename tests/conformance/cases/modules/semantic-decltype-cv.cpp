/* cf-test
purpose = "Attach both cv-qualifiers to the declared pointee type."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_cv.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_cv;
template<class... Ts> struct Seq {};
int verify(
    Seq<const volatile int *, const volatile short *, const volatile char *>) {
  return 42;
}
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
