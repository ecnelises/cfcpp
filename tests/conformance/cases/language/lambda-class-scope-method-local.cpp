/* cf-test
purpose = "Capture a local declared within the member function."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  struct L {
    int f(int x) {
      int n = x;
      return [&] { return n; }();
    }
  };
  return L{}.f(42);
}
