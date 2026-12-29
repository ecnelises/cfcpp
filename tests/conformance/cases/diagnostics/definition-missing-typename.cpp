/* cf-test
purpose = "A typename specifier does not supply missing template arguments."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f(typename N::X); // cf-fail
};
} // namespace N
int main() { return 42; }
