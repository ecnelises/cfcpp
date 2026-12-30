/* cf-test
purpose = "Read an integral constant in a local class method."
clauses = ["basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  const int n = 42;
  struct L {
    int f() { return n; }
  };
  return L{}.f();
}
