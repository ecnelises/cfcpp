/* cf-test
purpose = "Grant friendship through a type alias."
clauses = ["class.friend", "class.mem.general"]
mode = "run"
result = 42
years = [26]
*/
struct A;
using F = A;
class X {
  friend F, int;
  int n = 42;
};
struct A {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}); }
