/* cf-test
purpose = "Prefer a derived-to-base pointer conversion after a common conversion function"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {};
struct X {
  D d;
  operator D *() { return &d; }
};
int f(B *p) { return p->n; }
int f(void *) = delete;
int main() {
  X x{{{42}}};
  return f(x);
}
