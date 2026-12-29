/* cf-test
purpose = "A parameter type outside the default does not have complete-class context."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = int, typename X<int>::P V = 42> // cf-fail
  static int f();
};
} // namespace N
int main() { return 42; }
