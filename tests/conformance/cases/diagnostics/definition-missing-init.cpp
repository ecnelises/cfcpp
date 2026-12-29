/* cf-test
purpose = "A default member initializer still needs explicit template arguments for a namespace qualifier."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  int n = N::X::q; // cf-fail
};
} // namespace N
int main() { return 42; }
