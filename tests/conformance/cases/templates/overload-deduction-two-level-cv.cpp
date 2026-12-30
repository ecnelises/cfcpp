/* cf-test
purpose = "Drop only the pointer qualifier on a constant pointer to const."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(const int *n) { return *n + 1; }
int f(int *);
template<class T> int g(T (*p)(const T *const)) {
  int x = 41;
  return p(&x);
}
int main() { return g(f); }
