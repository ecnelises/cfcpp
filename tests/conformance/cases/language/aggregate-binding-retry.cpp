/* cf-test
purpose = "Clean up the first reference element when the next initializer throws, then retry the entire declaration."
clauses = ["except.ctor", "stmt.dcl", "class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int v;
  D(int x) : v(x) { ++live; }
  ~D() { --live; }
};
int attempts;
int get() {
  if (++attempts == 1)
    throw 1;
  return 4;
}
struct A {
  const D &d;
  int n;
};
const A &read() {
  static A a{D(38), get()};
  return a;
}
int main() {
  try {
    read();
    return 1;
  } catch (int) {
  }
  if (live)
    return 2;
  auto &a = read();
  if (live != 1 || attempts != 2)
    return 3;
  return a.d.v + a.n;
}
