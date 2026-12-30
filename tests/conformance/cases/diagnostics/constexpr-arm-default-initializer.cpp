/* cf-test
purpose = "Retain the separate instantiation demand of an explicit default member initializer."
clauses = ["class.default.ctor", "class.base.init", "temp.inst"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) != sizeof(int)); } // cf-fail
};
struct D {
  X<int> x{};
  D() = default;
};
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
