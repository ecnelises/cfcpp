/* cf-test
purpose = "A local alias cannot suppress a check in a later function."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f() { using N = T; }
  int g() {
    return N::X::q; // cf-fail
  }
};
} // namespace N
int main() { return 42; }
