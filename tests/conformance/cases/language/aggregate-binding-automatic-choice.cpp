/* cf-test
purpose = "Extend a reference in the selected aggregate prvalue into automatic storage."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int v;
  D(int x) : v(x) { ++live; }
  ~D() { --live; }
};
struct Q {
  const D &d;
};
bool which() { return true; }
int main() {
  Q q = which() ? Q{D(42)} : Q{D(2)};
  if (live != 1)
    return 2;
  return q.d.v;
}
