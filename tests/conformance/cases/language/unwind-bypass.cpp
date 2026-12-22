/* cf-test
purpose = "A return statement exits the inner try before destroying an outer variable."
clauses = ["except.ctor","stmt.return"]
mode = "run"
result = 42
hosted = false
*/
struct Fail {
  ~Fail() noexcept(false) { throw 42; }
};
int f() {
  Fail x;
  try {
    return 1;
  } catch (...) {
    return 2;
  }
}
int main() {
  try {
    return f();
  } catch (int e) {
    return e;
  }
}
