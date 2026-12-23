/* cf-test
purpose = "Materialize an implicitly converted conditional expression."
clauses = ["dcl.init.ref","conv.rval"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
void f(const X<int> &) {}
int main() {
  bool b = true;
  f(b ? 42 : 12);
  return total;
}
