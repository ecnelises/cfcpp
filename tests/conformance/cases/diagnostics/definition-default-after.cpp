/* cf-test
purpose = "A later alias cannot depend on the context of an earlier member template."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = T> static int f() { return sizeof(U) + 38; }
  using Z = typename X<int>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
