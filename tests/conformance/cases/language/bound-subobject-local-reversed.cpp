/* cf-test
purpose = "Follow a reversed array subscript during block cleanup."
clauses = ["class.temporary", "expr.sub"]
mode = "run"
result = 42
*/
int destroyed = 0;
struct X {
  int pad;
  int n;
  ~X() { ++destroyed; }
};
struct A {
  int a[3];
  ~A() { ++destroyed; }
};
int get() {
  const int &v = 1 [A{{1, 42, 8}}.a];
  return destroyed ? 1 : v;
}
int main() {
  int n = get();
  return n == 42 && destroyed == 1 ? 42 : 2;
}
