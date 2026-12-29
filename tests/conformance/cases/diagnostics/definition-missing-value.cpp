/* cf-test
purpose = "A namespace-qualified class template cannot qualify a static member."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  static constexpr int n = N::X::q; // cf-fail
};
} // namespace N
int main() { return 42; }
