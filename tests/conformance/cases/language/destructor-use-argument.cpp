/* cf-test
purpose = "Destroy a converting constructor result bound to a parameter."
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
  f(42);
  return total;
}
