/* cf-test
purpose = "Use the first invocation to select the owner in an inline function."
clauses = ["basic.def.odr", "stmt.dcl"]
mode = "run"
result = 42
*/
int live;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) { live += 1; }
  ~A() { live -= 1; }
};
inline const int &read(bool flag) {
  static const int &ref = flag ? A(42).a : A(7).b;
  return ref;
}
int main() {
  auto &r = read(true);
  if (live != 1 || &r != &read(false))
    return 1;
  return r;
}
