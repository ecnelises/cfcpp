/* cf-test
purpose = "An explicit specifier is outside a complete-class context."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  explicit(X<int>::q > 0) X(); // cf-fail
};
} // namespace N
int main() { return 42; }
