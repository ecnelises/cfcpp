/* cf-test
purpose = "Destroy a discarded copy at the end of the full-expression."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct T {
  int *n;
  ~T() { ++*n; }
};
int main() {
  int n = 41;
  T t{&n};
  (void)auto(t);
  return n;
}
