/* cf-test
purpose = "Ignore cv-qualification on a class type."
clauses = ["class.friend", "dcl.typedef"]
mode = "run"
result = 42
years = [26]
*/
struct A;
using F = const A;
class X {
  friend F, int;
  int n = 42;
};
struct A {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}); }
