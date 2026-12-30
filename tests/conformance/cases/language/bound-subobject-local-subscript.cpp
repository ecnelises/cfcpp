/* cf-test
purpose = "Preserve the containing object through a built-in subscript."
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
  const int &v = A{{1, 42, 8}}.a[1];
  return destroyed ? 1 : v;
}
int main() {
  int n = get();
  return n == 42 && destroyed == 1 ? 42 : 2;
}
