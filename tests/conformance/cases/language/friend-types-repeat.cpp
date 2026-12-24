/* cf-test
purpose = "Accept multiple references to the same friend."
clauses = ["class.friend", "class.mem.general"]
mode = "run"
result = 42
years = [26]
*/
struct A;
class X {
  friend A, A, A;
  int n = 42;
};
struct A {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}); }
