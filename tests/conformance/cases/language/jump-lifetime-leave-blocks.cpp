/* cf-test
purpose = "Destroy objects in two nested blocks in reverse construction order."
clauses = ["stmt.jump", "class.dtor"]
mode = "run"
result = 24
*/
int trace;
struct D {
  int n;
  D(int i) : n(i) {}
  ~D() { trace = trace * 10 + n; }
};
int main() {
  {
    D x(4);
    {
      D y(2);
      goto L;
    }
  }
L:
  return trace;
}
