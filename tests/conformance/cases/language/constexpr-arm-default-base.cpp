/* cf-test
purpose = "Delay a non-constexpr base initializer behind a defaulted constructor in a discarded statement."
clauses = ["class.default.ctor", "stmt.if", "class.base.init"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) != sizeof(int)); }
};
struct D : X<int> {
  D() = default;
};
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
