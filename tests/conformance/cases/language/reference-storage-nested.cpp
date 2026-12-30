/* cf-test
purpose = "Apply lifetime extension within every row of a multidimensional array."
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
R a[2][2]{};
int main() {
  if (live != 4 || &a[0][1].d == &a[1][1].d)
    return 1;
  return a[1][1].d.n + 38;
}
