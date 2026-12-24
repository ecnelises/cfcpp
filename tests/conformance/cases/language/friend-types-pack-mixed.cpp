/* cf-test
purpose = "Ignore non-class types during pack expansion."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> class X {
  int n = 42;
  friend T...;
};
struct A {
  static int get(X<int, A, void> x) { return x.n; }
};
int main() { return A::get({}); }
