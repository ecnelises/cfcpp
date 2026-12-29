/* cf-test
purpose = "A fixed template-id can contain another fixed template-id."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using F = typename X<X<int>>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
