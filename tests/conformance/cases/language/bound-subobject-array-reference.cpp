/* cf-test
purpose = "Keep the complete class alive for a reference to an array member."
clauses = ["class.temporary"]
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
using Array = int[3];
const Array &v = A{{1, 42, 8}}.a;
int main() { return destroyed ? 1 : v[1]; }
