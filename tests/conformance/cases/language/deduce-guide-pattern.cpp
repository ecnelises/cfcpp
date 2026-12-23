/* cf-test
purpose = "Deduction guides compare a nested type and constant argument against a forwarding reference."
clauses = ["over.match.class.deduct","temp.deduct.partial"]
mode = "run"
result = 42
*/
template <class U, int N> struct Box {};
template <class T> struct W {
  int n;
  template <class U> W(U &&) : n(sizeof(T)) {}
};
template <class U> W(U &&) -> W<char>;
template <class T, int N> W(Box<T, N> &) -> W<int>;
int main() {
  Box<int, 3> a;
  W w(a);
  return w.n + 38;
}
