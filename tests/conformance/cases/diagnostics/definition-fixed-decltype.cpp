/* cf-test
purpose = "A fixed decltype operand can require the primary definition."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using F = typename X<decltype(4)>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
