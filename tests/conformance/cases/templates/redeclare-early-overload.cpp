/* cf-test
purpose = "Use the selected pointer overload before either template definition appears."
clauses = ["temp.over.link","temp.deduct.partial"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T);
template <class T> int f(T *);
int main() {
  int i = 42;
  return f(&i);
}
template <class U> int f(U x) { return x + 1; }
template <class U> int f(U *p) { return *p; }
