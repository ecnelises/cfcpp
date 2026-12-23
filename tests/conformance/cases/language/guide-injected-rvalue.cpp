/* cf-test
purpose = "Deduce a class type through an injected rvalue reference."
clauses = ["over.match.class.deduct","temp.local"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  X(T i) : n(i) {}
  X(X &&v, int i) : n(i + v.n) {}
};
int main() {
  X x(X<int>(20), 22);
  return x.n;
}
