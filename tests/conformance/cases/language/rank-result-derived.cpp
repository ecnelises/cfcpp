/* cf-test
purpose = "Allow the base reference to bind to a converted derived lvalue"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {};
struct L {
  D d;
  operator D &() { return d; }
};
int f(B &x) { return x.n; }
int f(B &&) = delete;
int main() { return f(L{{{42}}}); }
