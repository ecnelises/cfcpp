/* cf-test
purpose = "A nested class cannot derive from the incomplete specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  struct Z : X<int> {}; // cf-fail
};
} // namespace N
int main() { return 42; }
