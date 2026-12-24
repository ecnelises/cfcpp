/* cf-test
purpose = "Preserve a single separator for an empty pack between friends."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
struct A;
struct B;
template <class... T> class X {
  friend A, T..., B;
  int n = 21;
};
struct A {
  static int get(X<> x) { return x.n; }
};
struct B {
  static int get(X<> x) { return x.n; }
};
int main() { return A::get({}) + B::get({}); }
