/* cf-test
purpose = "Evaluate a separately defined constexpr member of two specializations."
clauses = ["temp.mem.func","expr.const"]
mode = "run"
result = 42
*/
template <class T> struct S {
  T x;
  constexpr T f() const noexcept;
};
template <class T> constexpr T S<T>::f() const noexcept { return x; }
static_assert(S<int>{42}.f() == 42);
int main() { return S<short>{42}.f(); }
