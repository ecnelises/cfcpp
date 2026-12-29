/* cf-test
purpose = "A parameter type in a friend declaration must resolve a nondependent qualifier."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  friend void f(typename X<int>::P); // cf-fail
};
} // namespace N
int main() { return 42; }
