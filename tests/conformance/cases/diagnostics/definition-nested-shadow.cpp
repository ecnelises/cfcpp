/* cf-test
purpose = "A nested declaration stops hiding the outer template at the end of its scope."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  struct Z {
    struct X {};
  };
  using A = typename X<int>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
