/* cf-test
purpose = "Prefer a pointer to the base of the source class over void pointer."
clauses = ["over.match.class.deduct","over.ics.rank"]
mode = "run"
result = 42
*/
template <int N> struct X {
  int n = N;
  template <class A> X(A &&) {}
};
struct B {};
struct D : B {};
X(B *) -> X<42>;
X(void *) -> X<1>;
int main() {
  D d;
  X x(&d);
  return x.n;
}
