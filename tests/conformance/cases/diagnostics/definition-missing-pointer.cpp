/* cf-test
purpose = "An abstract pointer declarator still requires the class template arguments."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = N::X *; // cf-fail
};
} // namespace N
int main() { return 42; }
