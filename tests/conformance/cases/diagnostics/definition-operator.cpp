/* cf-test
purpose = "A noexcept expression inside a constraint is outside the exception specification."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f()
    requires(noexcept(X<int>::q)); // cf-fail
};
} // namespace N
int main() { return 42; }
