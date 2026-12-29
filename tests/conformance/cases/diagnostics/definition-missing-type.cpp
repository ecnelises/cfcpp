/* cf-test
purpose = "A type alias cannot name a class template without arguments."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = N::X; // cf-fail
};
} // namespace N
int main() { return 42; }
