/* cf-test
purpose = "A complete class is distinct from the unqualified template name."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  int f() {
    return N::X::q; // cf-fail
  }
};
} // namespace N
int main() { return 42; }
