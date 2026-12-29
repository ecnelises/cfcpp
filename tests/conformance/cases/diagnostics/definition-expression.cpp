/* cf-test
purpose = "A requirement parameter list does not introduce a function body."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f()
    requires requires(T a) {
      X<int>::q; // cf-fail
    };
};
} // namespace N
int main() { return 42; }
