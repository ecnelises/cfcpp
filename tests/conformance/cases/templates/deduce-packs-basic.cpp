/* cf-test
purpose = "Equal pack lengths do not imply matching elements"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {};
template <class... A, class... B> constexpr int f(L<A...>, L<B...>) {
  return sizeof...(A) * 20 + sizeof...(B);
}
int main() { return f(L<short, long>{}, L<char, double>{}); }
