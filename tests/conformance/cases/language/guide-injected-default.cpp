/* cf-test
purpose = "Preserve a nondefault second argument in an injected name."
clauses = ["over.match.class.deduct","temp.local"]
mode = "run"
result = 42
*/
template <class T, class V = T> struct X {
  T n;
  X(T v) : n(v) {}
  template <class U> X(const X &other, const U &i) : n(other.n + i) {}
};
int main() {
  X<int, char> x(20);
  X y(x, 22);
  X<int, char> &v = y;
  return v.n;
}
