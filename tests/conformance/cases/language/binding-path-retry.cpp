/* cf-test
purpose = "Reselect the initializer after an exception in a constructor."
clauses = ["stmt.dcl"]
mode = "run"
result = 42
*/
int live, called;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) {
    if (++called == 1)
      throw 7;
    ++live;
  }
  ~A() { --live; }
};
const int &read(bool p) {
  static const int &r = p ? A(1).a : A(41).b;
  return r;
}
int main() {
  try {
    read(true);
    return 2;
  } catch (int v) {
    if (v != 7 || live)
      return 3;
  }
  auto &r = read(false);
  if (live != 1 || called != 2 || &r != &read(true))
    return 4;
  return r;
}
