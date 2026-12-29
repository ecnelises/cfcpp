/* cf-test
purpose = "Completing a template default does not complete the following function parameter type."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = int> static int f(typename X<int>::P v = 42); // cf-fail
};
} // namespace N
int main() { return 42; }
