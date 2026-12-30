/* cf-test
purpose = "Preserve the array operand when it occurs to the right of the index."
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
const int &v = 1 [A{{1, 42, 8}}.a];
int main() { return destroyed ? 1 : v; }
