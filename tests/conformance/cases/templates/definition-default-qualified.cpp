/* cf-test
purpose = "A namespace path preserves the specialization used for a default template argument."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<int V = N::X<int>::q> // cf-fail
  static int f() {
    return V;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
