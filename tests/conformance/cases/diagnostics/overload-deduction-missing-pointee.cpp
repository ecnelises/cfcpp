/* cf-test
purpose = "Reject a callback missing const on the pointed-to data."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
int identity(int n) { return n + 1; }
int f(int *n) { return *n + 1; }
void f();
template<class T> int g(T (*p)(const T *)) {
  int x = 41;
  return p(&x);
}
int main() { return g(f); } // cf-fail
