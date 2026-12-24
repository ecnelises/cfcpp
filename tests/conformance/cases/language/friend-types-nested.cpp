/* cf-test
purpose = "Allow a nested type and an independent class as friends."
clauses = ["class.friend", "class.nest"]
mode = "run"
result = 42
years = [26]
*/
struct R {
  struct A;
};
struct B;
class X {
  friend R::A, B;
  int n = 42;
};
struct R::A {
  static int get(X x) { return x.n; }
};
int main() { return R::A::get({}); }
