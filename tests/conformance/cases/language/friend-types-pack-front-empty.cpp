/* cf-test
purpose = "Keep the trailing friend after an empty pack."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
struct A;
template <class... T> class X {
  friend T..., A;
  int n = 42;
};
struct A {
  static int get(X<> x) { return x.n; }
};
int main() { return A::get({}); }
