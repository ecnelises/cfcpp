/* cf-test
purpose = "Match a fixed const pointer value to a function taking an unqualified pointer."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(int *n) { return *n + 1; }
char f(char *);
template<class T> int g(T (*p)(int *const)) {
  int x = 41;
  return p(&x);
}
int main() { return g(f); }
