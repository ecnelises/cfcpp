/* cf-test
purpose = "Initialize the omitted aggregate elements only once in a local static array."
clauses = ["class.temporary", "stmt.dcl"]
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
const D &get(int i) {
  static R a[2]{};
  return a[i].d;
}
int main() {
  auto &x = get(1);
  if (live != 2 || &x == &get(0) || &x != &get(1))
    return 4;
  return x.n + 40;
}
