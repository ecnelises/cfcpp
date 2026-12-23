/* cf-test
purpose = "Prefer a reference binding without added const qualification."
clauses = ["over.match.class.deduct","over.ics.rank"]
mode = "run"
result = 42
*/
template <int N> struct X {
  int n = N;
  template <class A> X(A &&) {}
};
X(int &) -> X<42>;
X(const int &) -> X<1>;
int main() {
  int n = 0;
  X x(n);
  return x.n;
}
