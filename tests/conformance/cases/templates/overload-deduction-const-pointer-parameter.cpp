/* cf-test
purpose = "Ignore const on a by-value pointer inside the callback."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(int *n) { return *n + 1; }
int f(char *);
template<class T> int g(T (*p)(T *const)) {
  int x = 41;
  return p(&x);
}
int main() { return g(f); }
