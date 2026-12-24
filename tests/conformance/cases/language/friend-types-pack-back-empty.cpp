/* cf-test
purpose = "Keep the leading friend before an empty pack."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
struct A;
template <class... T> class X {
  friend A, T...;
  int n = 42;
};
struct A {
  static int get(X<> x) { return x.n; }
};
int main() { return A::get({}); }
