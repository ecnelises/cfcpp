/* cf-test
purpose = "Distinguish a pointer to const from a pointer to mutable data."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(const int *n) { return *n + 1; }
int f(int *);
template<class T> int g(T (*p)(const T *)) {
  int x = 41;
  return p(&x);
}
int main() { return g(f); }
