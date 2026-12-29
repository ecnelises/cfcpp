/* cf-test
purpose = "A global qualifier bypasses a shadowing template parameter."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class N> using A = typename ::N::X::P; // cf-fail
};
} // namespace N
int main() { return 42; }
