/* cf-test
purpose = "Pass a local variable to a qualified call."
clauses = ["dcl.ambig.res"]
mode = "run"
result = 42
*/
struct X {
  static int fn(int x = 42) { return x; }
};
template<class T> struct Y : X {};
struct C {
  int p;
  C(int x) : p(x) {}
};
int main() {
  int x = 42;
  C c(Y<int>::fn(x));
  return c.p;
}
