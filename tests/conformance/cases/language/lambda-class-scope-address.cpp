/* cf-test
purpose = "Capture the address of the current object's earlier member."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int *p = [&] { return &n; }();
};
int main() {
  X x;
  return x.p == &x.n ? *x.p : 0;
}
