/* cf-test
purpose = "Differentiate class packs of different lengths."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class... T> struct X {
  template<class U> friend int f(X, U) { return sizeof...(T); }
};
int main() { return f(X<int>{}, 0) + f(X<int, double>{}, 0) + 39; }
