/* cf-test
purpose = "Read an enclosing constant in a lambda without an odr-use."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  constexpr int n = 42;
  struct L {
    int f() {
      return [&] { return n; }();
    }
  };
  return L{}.f();
}
