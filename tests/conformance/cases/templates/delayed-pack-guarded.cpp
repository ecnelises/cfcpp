/* cf-test
purpose = "Do not expand incompatible packs inside a body rejected by its constraints"
clauses = ["temp.inst","temp.variadic","temp.constr.decl"]
mode = "run"
result = 42
hosted = false
*/
template <class...> struct L {};
template <class... A, class... B>
  requires(sizeof...(A) == sizeof...(B))
constexpr int f(L<A...>, L<B...>) {
  return ((sizeof(A) + sizeof(B)) + ... + 0);
}
template <class T, class U> constexpr int f(T, U) { return 42; }
static_assert(f(L<char>{}, L<char>{}) == 2);
int main() { return f(L<int>{}, L<char, int>{}); }
