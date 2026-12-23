/* cf-test
purpose = "Independent type packs can be empty or have different lengths"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {};
template <class... A, class... B> constexpr int f(L<A...>, L<B...>) {
  return sizeof...(A) * 40 + sizeof...(B);
}
static_assert(f(L<>{}, L<int, int>{}) == 2 && f(L<char>{}, L<>{}) == 40);
int main() { return f(L<short>{}, L<char, double>{}); }
