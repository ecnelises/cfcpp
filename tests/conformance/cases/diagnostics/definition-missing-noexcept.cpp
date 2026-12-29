/* cf-test
purpose = "An exception specification still requires a valid nested-name-specifier."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f() noexcept(N::X::q > 0); // cf-fail
};
} // namespace N
int main() { return 42; }
