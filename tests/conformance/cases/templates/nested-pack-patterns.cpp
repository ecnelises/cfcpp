/* cf-test
purpose = "An inner expansion, pack count and pack index consume only their own packs when a surrounding call or fold expands."
clauses = ["temp.variadic", "expr.prim.fold", "temp.inst"]
mode = "run"
result = 42
*/
template <class... Ts> constexpr int sum(Ts... xs) {
  return (0 + ... + xs);
}
template <class... Ts> constexpr int left(Ts... xs) {
  return (0 + ... + (sum(xs...) + xs));
}
template <class... Ts> constexpr int right(Ts... xs) {
  return (xs + ... + sum(xs...));
}
template <class... Ts> constexpr int sizes(Ts... xs) {
  return sum((sizeof...(xs) + xs)...);
}
template <class... A, class... B> constexpr int mixed(A... a, int n, B... b) {
  return sum(n, (a + sum(b...))...);
}
static_assert(left(8, 6) == 42 && right(10, 11) == 42);
static_assert(sizes() == 0 && sizes(18, 20L) == 42);
static_assert(mixed<int, int>(10, 12, 10, 5L) == 42);
#if __cpp_pack_indexing >= 202311L
template <class... Ts> constexpr int heads(Ts... xs) {
  return sum((xs + xs...[0])...);
}
static_assert(heads(10, 12) == 42);
#endif
int main() { return left(7, 7); }
