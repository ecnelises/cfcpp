/* cf-test
purpose = "Carry discarded use through nested first-declaration defaulted constructors."
clauses = ["class.default.ctor", "stmt.if", "dcl.fct.def.default"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) != sizeof(int)); }
};
struct D {
  struct M {
    X<int> x;
    M() = default;
  };
  M m;
  D() = default;
};
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
