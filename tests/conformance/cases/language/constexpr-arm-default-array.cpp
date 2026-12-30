/* cf-test
purpose = "Carry discarded use through the elements of a member array."
clauses = ["class.default.ctor", "stmt.if", "class.base.init"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) != sizeof(int)); }
};
struct D {
  X<int> x[2];
  D() = default;
};
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
