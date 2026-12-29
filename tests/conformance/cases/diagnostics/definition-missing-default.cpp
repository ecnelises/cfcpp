/* cf-test
purpose = "Default arguments still require a valid nested-name-specifier."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f(int i = N::X::q); // cf-fail
};
} // namespace N
int main() { return 42; }
