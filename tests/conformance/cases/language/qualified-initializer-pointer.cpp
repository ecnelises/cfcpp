/* cf-test
purpose = "Pass a qualified function name to a function pointer parameter."
clauses = ["dcl.ambig.res", "conv.func"]
mode = "run"
result = 42
*/
struct X {
  static int value() { return 42; }
};
template<class T> struct Y : X {};
struct C {
  int (*p)();
  C(int (*p)()) : p(p) {}
};
int main() {
  C c(Y<int>::value);
  return c.p();
}
