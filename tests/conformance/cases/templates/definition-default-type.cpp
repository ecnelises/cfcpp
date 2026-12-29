/* cf-test
purpose = "Use a fixed specialization in a member type default in a complete-class context since C++23."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = typename X<int>::P> // cf-fail
  static int f() {
    return sizeof(U) + 38;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
