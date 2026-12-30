/* cf-test
purpose = "Capture the member function's parameter by reference."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  struct L {
    int inc(int i) { return i + 2; }
    int f(int a) {
      return [&] { return a + 2; }();
    }
  };
  return L{}.f(40);
}
