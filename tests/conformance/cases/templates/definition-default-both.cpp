/* cf-test
purpose = "Successive type and constant template defaults have their own contexts."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = typename X<int>::P, int V = X<int>::q> // cf-fail
  static int f() {
    return V - sizeof(U) + 4;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
