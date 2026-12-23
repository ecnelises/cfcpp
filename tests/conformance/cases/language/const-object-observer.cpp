/* cf-test
purpose = "A const member function may update a mutable cache."
clauses = ["dcl.stc","dcl.type.cv"]
mode = "run"
result = 42
*/
struct X {
  int n;
  mutable int m;
  int get() const { return n + ++m; }
};
int main() {
  const X x{40, 0};
  return x.get() == 41 ? x.get() : 1;
}
