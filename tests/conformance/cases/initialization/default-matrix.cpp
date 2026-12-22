/* cf-test
purpose = "Nested default initialization visits the array elements in row-major order."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
int n;
struct T {
  int x = ++n;
};
int main() {
  T a[6][7];
  return a[5][6].x;
}
