/* cf-test
purpose = "Compute a fixed specialization size for a default template argument since C++23."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<int V = sizeof(X<int>)> // cf-fail
  static int f() {
    return V + 41;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
