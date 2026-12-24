/* cf-test
purpose = "Treat a template-id with an internal pack as one friend type."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class...> struct A;
template <class... T> class X {
  friend struct A<T...>;
  int n = 42;
};
template <class... T> struct A {
  static int get(X<T...> x) { return x.n; }
};
int main() { return A<int, int>::get({}); }
