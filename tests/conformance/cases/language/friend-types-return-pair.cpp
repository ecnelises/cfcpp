/* cf-test
purpose = "Ignore commas in a hidden friend return type."
clauses = ["class.friend", "class.mem"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class, class> struct Pair {
  int n;
};
template <class T> class X {
  T n = 42;
  friend Pair<T, T> f(X x) { return {x.n}; }
};
int main() { return f(X<int>{}).n; }
