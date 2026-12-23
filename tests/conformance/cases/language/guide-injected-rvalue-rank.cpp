/* cf-test
purpose = "Prefer an rvalue reference when binding a temporary."
clauses = ["over.match.class.deduct","over.ics.rank"]
mode = "run"
result = 42
*/
template <int N> struct X {
  int n = N;
  template <class A> X(A &&) {}
};
X(int &&) -> X<42>;
X(const int &) -> X<1>;
int main() {
  X x(0);
  return x.n;
}
