/* cf-test
purpose = "A virtual destructor does not require an unused ordinary member constructor body."
clauses = ["class.default.ctor", "stmt.if", "class.dtor"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) != sizeof(int)); }
};
struct D {
  X<int> x;
  D() = default;
  virtual ~D() = default;
};
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
