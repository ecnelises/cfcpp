/* cf-test
purpose = "Read a preceding member in both an init-capture and the lambda body."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 20;
  int result = [&, x = n + 2] { return x + n; }();
};
int main() {
  X x;
  return x.result;
}
