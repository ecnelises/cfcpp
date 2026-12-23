/* cf-test
purpose = "Preserve pointers and values as distinct overloads across declarations."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T);
template <class T> int f(T *);
template <class X> int f(X v) { return v; }
template <class Y> int f(Y *p) { return *p + 2; }
int main() {
  int n = 40;
  return f(&n);
}
