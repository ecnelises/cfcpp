/* cf-test
purpose = "A nested expansion and a trailing function pack can have different arities"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {};
template <class... A, class... B> constexpr int f(L<A...>, B... b) {
  return sizeof...(A) + (b + ... + 0);
}
int main() { return f(L<double, char>{}, 40); }
