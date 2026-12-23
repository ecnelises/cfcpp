/* cf-test
purpose = "Retain the selected member across visits to a block static union."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
int f() {
  static union {
    int i;
    double j;
  };
  return ++i;
}
int main() {
  int a = f();
  int b = f();
  return 40 * a + b;
}
