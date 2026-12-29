/* cf-test
purpose = "Expand a dependent pointer alias in a parameter."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using Ptr = T *;
template<class T> T f(Ptr<T>);
template<class U> U f(U *x) { return *x; }
int main() {
  int x = 42;
  return f(&x);
}
