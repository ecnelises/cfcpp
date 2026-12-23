/* cf-test
purpose = "Leave the initializer of an unused constexpr static member uninstantiated."
clauses = ["temp.inst","temp.static"]
mode = "run"
result = 42
*/
template <class T> struct S {
  static constexpr int n = T::value;
};
struct X {
  static constexpr int value = 42;
};
S<int> object;
static_assert(S<X>::n == 42);
int main() { return S<X>::n; }
