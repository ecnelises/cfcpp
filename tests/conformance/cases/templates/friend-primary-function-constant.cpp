/* cf-test
purpose = "Keep injected types distinct for different integral arguments."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<int N> struct X {
  template<class U> friend int f(X, U) { return N; }
};
int main() { return f(X<12>{}, 0) + f(X<30>{}, 0); }
