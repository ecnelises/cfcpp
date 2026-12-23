/* cf-test
purpose = "A selected function body cannot expand two packs of different sizes"
clauses = ["temp.variadic"]
mode = "diagnose"
code = "E.template.pack"
*/
template <class...> struct L {};
template <class... A, class... B> int f(L<A...>, L<B...>) {
  return ((sizeof(A) + sizeof(B)) + ... + 0); // cf-fail
}
int main() { return f(L<int>{}, L<int, int>{}); }
