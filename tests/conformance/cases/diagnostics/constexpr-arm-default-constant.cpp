/* cf-test
purpose = "Demand a constexpr member constructor body when required for constant evaluation."
clauses = ["class.default.ctor", "temp.inst", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct X {
  constexpr X() { static_assert(sizeof(T) != sizeof(int)); } // cf-fail
};
struct D {
  X<int> x;
  D() = default;
};
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
