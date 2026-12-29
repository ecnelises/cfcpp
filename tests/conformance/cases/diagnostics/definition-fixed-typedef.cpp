/* cf-test
purpose = "A typedef can supply a fixed argument at definition time."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  typedef int A;
  using F = typename X<A>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
