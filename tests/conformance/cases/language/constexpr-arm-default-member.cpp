/* cf-test
purpose = "Do not instantiate a runtime member constructor solely for a discarded use of a defaulted constructor."
clauses = ["class.default.ctor", "stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) != sizeof(int)); }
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
