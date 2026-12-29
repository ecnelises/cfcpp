/* cf-test
purpose = "Distinguish an alias of a pointer to const from a mutable pointer."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using P = const T *;
template<class T> int f(P<T>) { return 1; }
template<class U> int f(U *) { return 42; }
int main() {
  int x = 0;
  return f(&x);
}
