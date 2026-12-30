/* cf-test
purpose = "Keep comma side effects sequenced before construction on the chosen path."
clauses = ["stmt.dcl", "class.temporary"]
mode = "run"
result = 42
*/
int live, steps;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) {
    ++live;
    steps = 10 * steps + 2;
  }
  ~A() { --live; }
};
bool choose() {
  steps = 10 * steps + 1;
  return true;
}
int main() {
  static const int &r = (++steps, choose() ? (++steps, A(42).a) : A(1).b);
  if (live != 1 || steps != 122)
    return 1;
  return r;
}
