/* cf-test
purpose = "Retain default member temporaries in an omitted array suffix through block exit."
clauses = ["class.temporary", "dcl.init.aggr"]
mode = "run"
result = 42
*/
int live, next;
struct D {
  int n;
  D() : n(++next) { ++live; }
  ~D() { --live; }
};
struct R {
  const D &d = D{};
};
int main() {
  int n;
  {
    R a[3]{};
    if (live != 3 || &a[0].d == &a[1].d)
      return 1;
    n = a[2].d.n;
  }
  return live == 0 ? n + 39 : 2;
}
