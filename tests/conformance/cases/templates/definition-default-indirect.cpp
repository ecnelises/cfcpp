/* cf-test
purpose = "A local alias denotes the same specialization when forming a type default."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = X<int>;
  template<class U = typename A::P> // cf-fail
  static int f() {
    return sizeof(U) + 38;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
