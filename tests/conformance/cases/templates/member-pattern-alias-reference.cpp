/* cf-test
purpose = "Expand a dependent reference alias in a parameter."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using R = T &;
template<class T> int f(R<T>);
template<class U> int f(U &x) { return x; }
int main() {
  int x = 42;
  return f(x);
}
