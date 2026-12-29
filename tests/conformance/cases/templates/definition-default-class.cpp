/* cf-test
purpose = "The default of a member class template uses the same complete-class rule."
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
  struct Z {
    static int f() { return sizeof(U) + 38; }
  };
};
} // namespace N
int main() { return N::X<char>::Z<>::f(); }
