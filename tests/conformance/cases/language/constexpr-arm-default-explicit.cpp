/* cf-test
purpose = "Delay an explicit default constructor of a member when the enclosing initialization is discarded."
clauses = ["class.default.ctor", "stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  explicit X() { static_assert(sizeof(T) != sizeof(int)); }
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
