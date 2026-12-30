/* cf-test
purpose = "The return type of a generic lambda call cannot wait for the end of the unit."
clauses = ["temp.inst", "expr.prim.lambda"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct S {};
template<class T> struct Traits;
int get() {
  auto lam = []<class T>(T) { return Traits<T>::value; }; // cf-fail
  return lam(S{});
}
template<> struct Traits<S> {
  static constexpr int value = 42;
};
int main() { return get(); }
