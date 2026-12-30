/* cf-test
purpose = "Check the independent out-of-line defaulted definition even when calls are discarded."
clauses = ["class.default.ctor", "dcl.fct.def.default"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) != sizeof(int)); } // cf-fail
};
struct D {
  X<int> x;
  D();
};
D::D() = default;
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
