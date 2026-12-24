/* cf-test
purpose = "Expand a pack after a fixed friend."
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
struct B {
  static int get(X<B> x) { return x.n; }
};
int main() { return B::get({}); }
