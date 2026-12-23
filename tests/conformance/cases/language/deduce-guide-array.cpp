/* cf-test
purpose = "An array-reference guide wins over a generic forwarding reference."
clauses = ["over.match.class.deduct","temp.deduct.partial"]
mode = "run"
result = 42
*/
template <class T> struct W {
  int n;
  template <class U> W(U &&) : n(sizeof(T)) {}
};
template <class U> W(U &&) -> W<char>;
template <class T, unsigned N> W(T (&)[N]) -> W<int>;
int main() {
  int a[2];
  W w(a);
  return w.n + 38;
}
