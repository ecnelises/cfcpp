/* cf-test
purpose = "A braced initializer cannot supply the missing class definition."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  X<int> obj{}; // cf-fail
};
} // namespace N
int main() { return 42; }
