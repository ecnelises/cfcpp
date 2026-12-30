/* cf-test
purpose = "Check a discarded construction without instantiating an unused constructor body."
clauses = ["basic.def.odr", "class.ctor", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) == 0); }
};
int main() {
  if constexpr (false) {
    X<int> x;
  }
  return 42;
}
