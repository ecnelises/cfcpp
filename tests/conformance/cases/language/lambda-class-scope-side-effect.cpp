/* cf-test
purpose = "Modify the current object from its default member initializer."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 40;
  int result = [&] { return ++n; }();
};
int main() {
  X x;
  return x.n == 41 ? x.result + 1 : 0;
}
