/* cf-test
purpose = "Specialization identity distinguishes two partitions of the same types"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {};
template <class... A, class... B> constexpr int f(L<A...>, L<B...>) {
  return sizeof...(A) * 40 + sizeof...(B);
}
static_assert(f(L<int>{}, L<int, int>{}) == 42);
static_assert(f(L<int, int>{}, L<int>{}) == 81);
int main() { return f(L<int>{}, L<int, int>{}); }
