/* cf-test
purpose = "Measuring a reference requires a complete referent."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using R = int[sizeof(X<int> &)]; // cf-fail
};
} // namespace N
int main() { return 42; }
