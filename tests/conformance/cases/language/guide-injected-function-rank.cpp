/* cf-test
purpose = "Prefer an lvalue reference to function in guide resolution."
clauses = ["over.match.class.deduct","over.ics.rank"]
mode = "run"
result = 42
*/
template <int N> struct X {
  int n = N;
  template <class A> X(A &&) {}
};
using F = int();
X(F &) -> X<42>;
X(F &&) -> X<1>;
int f() { return 0; }
int main() {
  X x(f);
  return x.n;
}
