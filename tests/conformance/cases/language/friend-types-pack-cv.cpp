/* cf-test
purpose = "Use the underlying class identity of each qualified pack element."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 42;
};
struct A {
  static int get(X<const A, volatile A> x) { return x.n; }
};
int main() { return A::get({}); }
