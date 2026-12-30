/* cf-test
purpose = "Distinguish explicit pointer arithmetic from array subscripting."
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
const int &r = *(A{{1, 42, 8}}.a + 1);
int main() { return destroyed == 1 ? 42 : 1; }
