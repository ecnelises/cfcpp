/* cf-test
purpose = "Expand a pack before a fixed friend."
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
  static int get(X<int> x) { return x.n; }
};
int main() { return A::get({}); }
