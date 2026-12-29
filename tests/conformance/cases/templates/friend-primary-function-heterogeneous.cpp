/* cf-test
purpose = "Allow a fixed injected name and an independent specialization in the same list."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> friend int f(X const &, X<U> const &) { return sizeof(T); }
};
int main() { return f(X<int>{}, X<int>{}) + f(X<double>{}, X<int>{}) + 30; }
