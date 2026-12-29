/* cf-test
purpose = "A function return type cannot use an undeduced class template."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  N::X f(); // cf-fail
};
} // namespace N
int main() { return 42; }
