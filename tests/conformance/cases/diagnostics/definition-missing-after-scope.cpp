/* cf-test
purpose = "A nested template parameter hides a namespace only in its own template."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class N> using A = typename N::X::P;
  using B = typename N::X::P; // cf-fail
};
} // namespace N
int main() { return 42; }
