/* cf-test
purpose = "Destroy completed members of a failed owner before retrying the other arm."
clauses = ["stmt.dcl"]
mode = "run"
result = 42
*/
int live, called;
struct M {
  M() { ++live; }
  ~M() { --live; }
};
struct A {
  M m;
  int a = 41, b = 42;
  A() {
    if (++called == 1)
      throw 7;
  }
};
const int &read(bool p) {
  static const int &r = p ? A{}.a : A{}.b;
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
