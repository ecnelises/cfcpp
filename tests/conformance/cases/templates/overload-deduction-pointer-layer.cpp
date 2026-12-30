/* cf-test
purpose = "Deduce through a pointer argument of the callback."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
int f(int *a) { return *a + 1; }
int f(double *);
template<class T> int g(T (*p)(T *)) {
  int x = 41;
  return p(&x);
}
int main() { return g(f); }
