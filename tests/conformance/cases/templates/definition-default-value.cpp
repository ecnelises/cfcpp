/* cf-test
purpose = "Read a fixed specialization in a constant template parameter default since C++23."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<int V = X<int>::q> // cf-fail
  static int f() {
    return V;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
