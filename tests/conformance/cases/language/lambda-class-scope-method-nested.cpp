/* cf-test
purpose = "Capture the outer lambda's variable in a local class method."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  struct L {
    int inc(int i) { return i + 2; }
    int f(int a) {
      return [&] {
        int n = 40;
        return [&](int a) { return a + n; }(2);
      }();
    }
  };
  return L{}.f(40);
}
