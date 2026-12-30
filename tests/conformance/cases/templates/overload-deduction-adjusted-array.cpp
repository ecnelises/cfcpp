/* cf-test
purpose = "Match an array parameter adjusted inside a callback signature."
clauses = ["temp.deduct.call", "dcl.fct"]
mode = "run"
result = 42
*/
int f(int *x) { return *x + 1; }
char f(int);
template<class T> int g(T (*p)(T a[3])) {
  int a[3] = {41};
  return p(a);
}
int main() { return g(f); }
