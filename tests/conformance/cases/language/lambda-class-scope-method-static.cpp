/* cf-test
purpose = "Access a block static through a lambda in a member function."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  static int n = 42;
  struct L {
    int f() {
      return [&] { return n; }();
    }
  };
  return L{}.f();
}
