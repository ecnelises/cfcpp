/* cf-test
purpose = "Reenter a nested block and destroy the current local before each exit."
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
  int i = 0;
  goto L;
  {
    int x;
  L:
    x = i++ ? 2 : 4;
    D d(x);
    if (i < 2)
      goto out;
    goto end;
  }
out:
  goto L;
end:
  return trace;
}
