/* cf-test
purpose = "A second template parameter has its own default context."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = int, int V = X<int>::q> // cf-fail
  static int f() {
    return V;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
