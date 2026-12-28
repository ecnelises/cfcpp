/* cf-test
purpose = "An object pointer caught by a void pointer handler cannot be recovered as an unrelated type in constant evaluation."
clauses = ["except.handle", "conv.ptr", "expr.static.cast", "expr.const"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int read() {
  int n = 42;
  try {
    throw &n;
  } catch (void *v) {
    return *static_cast<long *>(v); // cf-fail
  }
  return 0;
}
constexpr auto x = read();
int main() { return 42; }
