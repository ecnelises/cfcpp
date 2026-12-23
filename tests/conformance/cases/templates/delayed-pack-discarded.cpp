/* cf-test
purpose = "Do not expand the body of an overload that loses to an ordinary function"
clauses = ["temp.inst","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class...> struct L {};
template <class... A, class... B> int f(L<A...>, L<B...>) {
  return ((sizeof(A) + sizeof(B)) + ... + 0);
}
int f(L<short>, L<char, int>) { return 42; }
int main() { return f(L<short>{}, L<char, int>{}); }
