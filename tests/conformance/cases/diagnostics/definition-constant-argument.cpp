/* cf-test
purpose = "A fixed constant template argument can require a specialization before its definition."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<int I> struct X {
  using P = int[I];
  static constexpr int q = 42;
  using A = typename X<4>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
