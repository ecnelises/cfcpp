/* cf-test
purpose = "Retain the injected argument in a constructor template."
clauses = ["over.match.class.deduct","temp.local"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  X(T v) : n(v) {}
  template <class U> X(const X &other, U i) : n(other.n + i) {}
};
int main() {
  X<int> x(20);
  X y(x, 22);
  return y.n;
}
