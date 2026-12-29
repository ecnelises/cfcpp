/* cf-test
purpose = "A cast target cannot use an undeduced template as a pointer element."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = decltype(static_cast<N::X *>(nullptr)); // cf-fail
};
} // namespace N
int main() { return 42; }
