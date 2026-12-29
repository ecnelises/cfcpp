/* cf-test
purpose = "A constraint on an unused member can still require a definition."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
template<class>
concept Good = true;
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f()
    requires Good<typename X<int>::P>; // cf-fail
};
} // namespace N
int main() { return 42; }
