/* cf-test
purpose = "Bind through a built-in array subscript."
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
const int &v = A{{1, 42, 8}}.a[1];
int main() { return destroyed ? 1 : v; }
