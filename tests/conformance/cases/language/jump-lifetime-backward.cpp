/* cf-test
purpose = "Reconstruct a local after a backward transfer over its declaration."
clauses = ["stmt.jump", "basic.life"]
mode = "run"
result = 42
*/
int trace;
struct D {
  int n;
  D(int i) : n(i) {}
  ~D() { trace = trace * 10 + n; }
};
int main() {
  int n = 0;
  {
  start:
    D x(n++ ? 2 : 4);
    if (n == 1)
      goto start;
  }
  return trace;
}
