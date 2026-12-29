/* cf-test
purpose = "A member typedef can require a fixed specialization to be complete."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  typedef typename X<int>::P R; // cf-fail
};
} // namespace N
int main() { return 42; }
