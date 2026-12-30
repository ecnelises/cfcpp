/* cf-test
purpose = "Read a member initialized by a constructor mem-initializer."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n;
  int result = [&] { return n + 2; }();
  X() : n(40) {}
};
int main() {
  X x;
  return x.result;
}
