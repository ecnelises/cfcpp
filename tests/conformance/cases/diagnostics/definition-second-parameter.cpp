/* cf-test
purpose = "A default argument stops at the end of its parameter."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f(int a = 0, typename X<int>::P b = 2); // cf-fail
};
} // namespace N
int main() { return 42; }
