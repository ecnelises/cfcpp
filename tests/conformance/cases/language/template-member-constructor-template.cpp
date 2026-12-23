/* cf-test
purpose = "Match a constructor template and its out-of-class member initializer."
clauses = ["temp.mem","class.ctor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  template <class U> explicit X(U);
};
template <class A> template <class B> X<A>::X(B x) : n(x) {}
int main() {
  X<int> obj(42);
  return obj.n;
}
