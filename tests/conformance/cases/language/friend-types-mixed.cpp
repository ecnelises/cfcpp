/* cf-test
purpose = "Ignore non-class types without skipping subsequent friends."
clauses = ["class.friend", "class.mem.general"]
mode = "run"
result = 42
years = [26]
*/
struct A;
using Number = int;
class X {
  friend int, Number, A, double;
  int n = 42;
};
struct A {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}); }
