/* cf-test
purpose = "Grant access independently to two ordinary class names."
clauses = ["class.friend", "class.mem.general"]
mode = "run"
result = 42
years = [26]
*/
struct A;
struct B;
class X {
  friend A, B;
  int n = 21;
};
struct A {
  static int get(X x) { return x.n; }
};
struct B {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}) + B::get({}); }
