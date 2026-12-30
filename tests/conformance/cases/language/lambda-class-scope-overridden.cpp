/* cf-test
purpose = "Suppress the default initializer and its side effects when the constructor names the member."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 40;
  int result = [&] { return ++n; }();
  X() : result(2) {}
};
int main() {
  X x;
  return x.n + x.result;
}
