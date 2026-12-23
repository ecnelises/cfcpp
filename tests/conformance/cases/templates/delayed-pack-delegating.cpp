/* cf-test
purpose = "An uncalled constructor template does not expand its member initializer"
clauses = ["temp.inst","class.base.init"]
mode = "run"
result = 42
hosted = false
*/
template <class...> struct L {};
struct S {
  int n;
  template <class... A, class... B>
  S(L<A...>, L<B...>) : n(((sizeof(A) + sizeof(B)) + ... + 0)) {}
  S(L<char>) : n(42) {}
};
int main() { return S(L<char>{}).n; }
