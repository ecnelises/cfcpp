/* cf-test
purpose = "A variable template initializer is outside a complete-class context."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U> static inline int n = X<int>::q; // cf-fail
};
} // namespace N
int main() { return 42; }
