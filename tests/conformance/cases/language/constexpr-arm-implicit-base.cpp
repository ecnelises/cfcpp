/* cf-test
purpose = "Do not require a base constructor body for discarded default initialization."
clauses = ["basic.def.odr", "class.base.init"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) == 0); }
};
struct D : X<int> {};
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
