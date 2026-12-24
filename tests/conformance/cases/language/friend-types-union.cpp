/* cf-test
purpose = "Allow a named union in the list."
clauses = ["class.friend", "class.union"]
mode = "run"
result = 42
years = [26]
*/
union A;
struct B;
class X {
  friend union A, B;
  int n = 42;
};
union A {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}); }
