/* cf-test
purpose = "A static assertion must resolve nondependent qualified names."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  static_assert(X<int>::q > 0); // cf-fail
};
} // namespace N
int main() { return 42; }
