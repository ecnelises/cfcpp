/* cf-test
purpose = "Prefer a lambda parameter over the enclosing member."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 10;
  int result = [&](int n) { return n; }(42);
};
int main() {
  X x;
  return x.result;
}
