/* cf-test
purpose = "Ignore non-class pack elements while retaining const class types."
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
  static int get(X<void, int *, A &, const A> x) { return x.n; }
};
int main() { return A::get({}); }
