/* cf-test
purpose = "A namespace-qualified class template has no object size by itself."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  static_assert(sizeof(N::X) > 0); // cf-fail
};
} // namespace N
int main() { return 42; }
