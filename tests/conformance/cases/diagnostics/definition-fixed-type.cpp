/* cf-test
purpose = "A fixed type alias is a nondependent argument of the incomplete specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = int;
  using F = typename X<A>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
