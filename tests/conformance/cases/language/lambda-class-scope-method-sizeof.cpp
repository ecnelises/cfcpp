/* cf-test
purpose = "Use the enclosing variable in sizeof in a local class method."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  struct L {
    int inc(int i) { return i + 2; }
    int f(int a) {
      return [&] { return sizeof(n) == sizeof(int) ? 42 : 0; }();
    }
  };
  return L{}.f(40);
}
