/* cf-test
purpose = "Retry a static reference when a throw-expression was selected before construction."
clauses = ["stmt.dcl"]
mode = "run"
result = 42
*/
int live, attempts;
struct D {
  int x;
};
struct A {
  D p, q;
  A(int n) : p{n}, q{n + 1} { ++live; }
  ~A() { --live; }
};
const D &get(bool yes) {
  static const D &d = ++attempts == 1 ? throw 7 : (yes ? A(1).p : A(41).q);
  return d;
}
int main() {
  try {
    get(true);
    return 1;
  } catch (int i) {
    if (i != 7 || live)
      return 2;
  }
  auto &d = get(false);
  if (live != 1 || attempts != 2)
    return 3;
  return d.x;
}
