/* cf-test
purpose = "Bind once to a member selected when the static declaration is first reached."
clauses = ["class.temporary", "stmt.dcl"]
mode = "run"
result = 42
*/
int live, called;
struct Data {
  int a, b;
  Data(int n) : a(n), b(n + 1) { ++live; }
  ~Data() { --live; }
};
bool choose() {
  ++called;
  return true;
}
const int &hold() {
  static const auto &ref = choose() ? Data(42).a : Data(7).b;
  return ref;
}
int main() {
  auto &a = hold();
  auto &b = hold();
  if (live != 1 || called != 1 || &a != &b)
    return 2;
  return a;
}
