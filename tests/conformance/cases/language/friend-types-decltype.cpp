/* cf-test
purpose = "Use decltype as a friend type specifier."
clauses = ["class.friend", "dcl.type.decltype"]
mode = "run"
result = 42
years = [26]
*/
struct A;
extern A a;
class X {
  friend decltype(a), int;
  int n = 42;
};
struct A {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}); }
