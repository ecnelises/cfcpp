/* cf-test
purpose = "Preserve an explicit lvalue element and construct owners only for the remaining elements."
clauses = ["class.temporary"]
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
D existing;
R a[4] = {{existing}};
int main() {
  if (live != 4 || &a[0].d != &existing || &a[2].d == &a[3].d)
    return 1;
  return a[3].d.n + 38;
}
