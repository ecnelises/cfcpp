/* cf-test
purpose = "Distinguish a reference alias from a reference to const."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using R = T &;
template<class T> int f(R<T>) { return 42; }
template<class U> int f(const U &) { return 1; }
int main() {
  int x = 0;
  return f(x);
}
