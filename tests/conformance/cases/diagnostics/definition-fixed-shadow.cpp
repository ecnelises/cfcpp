/* cf-test
purpose = "A nearer fixed alias hides an enclosing dependent type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using U = T;
  struct A {
    using U = int;
    using I = typename X<U>::P; // cf-fail
  };
};
} // namespace N
int main() { return 42; }
