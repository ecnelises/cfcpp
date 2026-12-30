/* cf-test
purpose = "Type check a discarded new expression without instantiating the constructor body."
clauses = ["basic.def.odr", "expr.new"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) == 0); }
};
int main() {
  if constexpr (false) {
    new X<int>;
  }
  return 42;
}
