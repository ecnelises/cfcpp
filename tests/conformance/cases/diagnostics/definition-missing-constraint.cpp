/* cf-test
purpose = "A qualified template cannot stand in for the injected class in a type requirement."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f()
    requires requires {
      typename N::X::P; // cf-fail
    };
};
} // namespace N
int main() { return 42; }
