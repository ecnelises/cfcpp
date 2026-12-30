/* cf-test
purpose = "Call a const member declared later in the class."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 40;
  int result = [&] { return f(2); }();
  int f(int a) const { return n + a; }
};
int main() {
  X x;
  return x.result;
}
