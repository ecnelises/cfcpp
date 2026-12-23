/* cf-test
purpose = "Prefer a more specialized generated guide to a generic user guide."
clauses = ["over.match.class.deduct","temp.local","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  X(T v) : n(v) {}
  template <class U> X(const X &other, U i) : n(other.n + i) {}
};
template <class A, class B> X(A, B) -> X<bool>;
int main() {
  X<int> x(20);
  X y(x, 22);
  return y.n;
}
