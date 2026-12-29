/* cf-test
purpose = "Namespace qualification does not make the primary complete."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using R = typename N::X<int>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
