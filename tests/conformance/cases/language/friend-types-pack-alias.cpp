/* cf-test
purpose = "Expand an alias template naming different friends."
clauses = ["class.friend", "temp.variadic", "temp.alias"]
mode = "run"
result = 42
years = [26]
*/
template <class T> using F = typename T::type;
template <class... Ts> class X {
  friend F<Ts>...;
  int n = 42;
};
struct A {
  using type = A;
  static int get(X<A> x) { return x.n; }
};
int main() { return A::get({}); }
