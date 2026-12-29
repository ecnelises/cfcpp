/* cf-test
purpose = "A nested class alias still requires a definition of the outer specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  struct Z {
    using A = typename X<int>::P; // cf-fail
  };
};
} // namespace N
int main() { return 42; }
