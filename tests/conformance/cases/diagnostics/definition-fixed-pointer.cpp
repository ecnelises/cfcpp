/* cf-test
purpose = "A pointer type can itself be the fixed template argument."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using F = typename X<int *>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
