/* cf-test
purpose = "A complete-class context ends before the following declaration."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f() { int i = 1; }

public:
  using A = typename X<int>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
