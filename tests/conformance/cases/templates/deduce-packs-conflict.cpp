/* cf-test
purpose = "Deduction fails if the same pack occurs with inconsistent lengths"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {};
template <class... A> constexpr int f(L<A...>, L<A...>) { return 0; }
template <class A, class B> constexpr int f(A, B) { return 42; }
static_assert(f(L<int>{}, L<int>{}) == 0);
int main() { return f(L<short>{}, L<short, double>{}); }
