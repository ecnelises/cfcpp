/* cf-test
purpose = "An expansion of one constant pack leaves the other pack untouched"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <int... N> struct L {};
template <int... A, int... B> constexpr int f(L<A...>, L<B...>) {
  return (A + ... + 0) + (B + ... + 0);
}
int main() { return f(L<11, 29>{}, L<2>{}); }
